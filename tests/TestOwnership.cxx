#define UNIT_TESTS 1

#include "analysis/Lockset.h"
#include "analysis/Ownership.h"
#include "analysis/ThreadResolver.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/AsmParser/Parser.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Support/raw_ostream.h"
#include <string>

static const std::string PRELUDE = R"(
@g = global ptr null
@m = global [40 x i8] zeroinitializer
declare ptr @malloc(i64)
declare void @free(ptr)
declare ptr @ext()
declare void @use(ptr)
declare i32 @pthread_mutex_lock(ptr)
declare i32 @pthread_mutex_unlock(ptr)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
)";

class OwnershipTest {
class Fixture {
public:
    llvm::LLVMContext ctx;

    std::unique_ptr<llvm::Module> mod;
    std::unique_ptr<OperationIndex> index;
    std::unique_ptr<ProgramAnalysis> p;
    std::unique_ptr<PointsToAnalysis> pta;
    std::vector<SyncEvent> sync;
    std::unique_ptr<ThreadResolver> threads;
    std::unique_ptr<Lockset> ls;
    std::unique_ptr<Ownership> own;

    Fixture(const std::string &body) {
        llvm::SMDiagnostic err;
        mod = llvm::parseAssemblyString(PRELUDE + body, err, ctx);
        if (!mod) {
            err.print("", errs());
        }

        index = std::make_unique<OperationIndex>("../profiles/posix");
        p = std::make_unique<ProgramAnalysis>();
        p->index(*mod);
        promoteWrappers(*index, *p);

        pta = std::make_unique<PointsToAnalysis>(*p, *index);
        pta->run();

        sync = buildSyncEvents(*p, *pta, *index);

        threads = std::make_unique<ThreadResolver>(*p, *pta, *index, sync);
        threads->run();

        ls = std::make_unique<Lockset>(*p, *pta, *threads, sync, *index);
        ls->run();

        own = std::make_unique<Ownership>(*p, *pta, *ls, *threads, *index);
         own->run();
    }

    const llvm::Function *fn(std::string name) const {
        const llvm::Function *f = mod->getFunction(name);
        return f;
    }

    const llvm::Value *val(std::string f, std::string name) const {
        for (const llvm::Argument &a : fn(f)->args())
            if (a.getName() == name)
                return &a;

        for (const llvm::Instruction &instr : llvm::instructions(*fn(f))) {
            if (instr.getName() == name)
                return &instr;
        }

        return nullptr;
    }

    const llvm::Instruction *instr(std::string f, std::string name) const {
        return llvm::cast<llvm::Instruction>(val(f, name));
    }

    void enter(std::string f) {
        own->analyzeFunction(*fn(f));
    }

};
public:

static void test_libc() {
    Fixture test(R"(
        define internal ptr @make() {
            %p = call ptr @malloc(i64 8)
            ret ptr %p
        }

        define internal ptr @leak() {
            %p = call ptr @malloc(i64 8)
            store ptr %p, ptr @g
            ret ptr %p
        }

        define internal ptr @global() {
            %p = load ptr, ptr @g
            ret ptr %p
        }

        define i32 @main() {
            %a = call ptr @malloc(i64 8)
            %e = call ptr @ext()
            %make_x = call ptr @make()
            %leak_y = call ptr @leak()
            %global_g = call ptr @global()
            ret i32 0
        }
    )");

    auto call = [&](std::string &name) -> const llvm::CallBase&  {
        return *llvm::cast<llvm::CallBase>(test.instr("main", name));
    };

    assert(test.own->_returning.contains(test.fn("make")));
    assert(!test.own->_returning.contains(test.fn("leak")));
    assert(!test.own->_returning.contains(test.fn("global")));
}

static void test_root() {
    Fixture fixture(R"(
        define i32 @main(i1 %c) {
        entry:
          %a = call ptr @malloc(i64 16)
          %b = call ptr @malloc(i64 16)
          %a4 = getelementptr i8, ptr %a, i64 4
          %a8 = getelementptr i8, ptr %a4, i64 4
          %e = call ptr @ext()
          %s = select i1 %c, ptr %a, ptr null
          %sx = select i1 %c, ptr %a, ptr %e
          %loc = alloca i32
          %gl = load ptr, ptr @g
          br i1 %c, label %l, label %r
        l:
          br label %j
        r:
          br label %j
        j:
          %ph = phi ptr [ %a, %l ], [ %b, %r ]
          %phx = phi ptr [ %a, %l ], [ %gl, %r ]
          ret i32 0
        }
        )"
    );

    fixture.enter("main");
    auto root = [&](std::string n) {
        return fixture.own->getRootOf(fixture.val("main", n));
    };

    assert(root("a") == fixture.val("main", "a"));
    assert(root("a4") == fixture.val("main", "a"));
    assert(root("a8") == fixture.val("main", "a"));
    assert(root("s") == fixture.val("main", "s"));
    assert(root("loc") == fixture.val("main", "loc"));
    assert(root("ph") == fixture.val("main", "ph"));

    assert(root("e") == nullptr); // unknown externs have no root
    assert(root("gl") == nullptr); // load from globals havve no root
    assert(root("phx") == nullptr); // phi with unknown incoming val has no root
    assert(root("sx") == nullptr); // select of a root and unowned value has no root

}

};

int main() {
    OwnershipTest::test_libc();
    return 0;
}

