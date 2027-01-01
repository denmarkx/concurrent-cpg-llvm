#include "llvm/IR/Instruction.h"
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

    const llvm::Instruction *nthInstr(std::string f, unsigned int opCode, unsigned int n) const {
        for (const llvm::Instruction &i : llvm::instructions(*fn(f))) {
            if (i.getOpcode() == opCode && n-- == 0)
                return &i;
        }

        return nullptr;
    }

    const llvm::Argument *arg(std::string f, std::string name) const {
        return llvm::cast<llvm::Argument>(val(f, name));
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

static void test_groups() {
    Fixture test(R"(
        define i32 @main(i1 %c) {
        entry:
          %a = call ptr @malloc(i64 16)
          %b = call ptr @malloc(i64 16)
          %d = call ptr @malloc(i64 16)
          %ph = select i1 %c, ptr %a, ptr %b
          ret i32 0
        }
        )"
    );

    test.enter("main");

    auto grp = [&](std::string n) {
        return test.own->getGroupOf(test.val("main", n));
    };

    assert(grp("a") == grp("ph"));    
    assert(grp("b") == grp("ph"));
    assert(grp("d") != grp("ph"));

    test.own->_parent[test.val("main", "d")] = test.val("main", "a");
    assert(grp("d") == grp("a"));
    assert(grp("d") == grp("b"));

    // should be unchanged
    test.own->_parent[test.val("main", "d")] = test.val("main", "a");
    assert(grp("d") == grp("a"));
    assert(grp("d") == grp("b"));

}

static void test_reaches() {
    Fixture test(R"(
        define i32 @main(i1 %c) {
        entry:
          %a = call ptr @malloc(i64 8)
          store i8 1, ptr %a
          br i1 %c, label %mid, label %end
        mid:
          %b = call ptr @malloc(i64 8)
          br label %end
        end:
          store i8 2, ptr %a
          br i1 %c, label %entry2, label %out
        entry2:
          br label %end
        out:
          ret i32 0
        }
        )"
    );

    const llvm::Instruction *s1 = test.nthInstr("main", llvm::Instruction::Store, 0);
    const llvm::Instruction *s2 = test.nthInstr("main", llvm::Instruction::Store, 1);
    const llvm::Instruction *b = test.instr("main", "b");

    llvm::SmallPtrSet<const llvm::Instruction*, 4> none;
    llvm::SmallPtrSet<const llvm::Instruction*, 4> onB;
    onB.insert(b);

    assert(test.own->reaches(s1, s2, none));
    assert(test.own->reaches(s1, s2, onB));
    assert(!test.own->reaches(s2, s1, none));
    assert(test.own->reaches(s2, s2, none));
}

static void test_blockers() {
    Fixture test(R"(
        define i32 @main() {
          %a = call ptr @malloc(i64 8)
          %slot = alloca ptr
          %x = call ptr @malloc(i64 8)
          store ptr %x, ptr %slot
          %y = load ptr, ptr %slot
          store i8 1, ptr %y
          ret i32 0
        }
    )");

    test.enter("main");

    llvm::SmallPtrSet<const llvm::Instruction*, 4> out;
    test.own->getBlockersOf(test.val("main", "a"), out);
    
    assert(out.size() == 1);
    assert(out.contains(test.instr("main", "a")));

    out.clear();

    const llvm::Value *rootOfY = test.own->getRootOf(test.val("main", "y"));
    assert(rootOfY == test.val("main", "y")); // load from local holidng its root

    test.own->getBlockersOf(rootOfY, out);

    // slot load's next instance is made by the stores to that slot
    assert(out.contains(test.nthInstr("main", llvm::Instruction::Store, 0)));
}

static void test_deque() {
    // head ptr is just a global..just to keep it simple

    Fixture test(R"(
        @head = global ptr null
        define i32 @main() {
          %u = call i32 @pthread_mutex_lock(ptr @m)
          %job = load ptr, ptr @head
          %next = load ptr, ptr %job
          store ptr %next, ptr @head
          %v = call i32 @pthread_mutex_unlock(ptr @m)
          %nolock = load ptr, ptr @head
          store ptr null, ptr @head
          call void @before()
          ret i32 0
        }

        define internal void @before() {
          %u = call i32 @pthread_mutex_lock(ptr @m)
          store ptr null, ptr @head
          %peek = load ptr, ptr @head
          %v = call i32 @pthread_mutex_unlock(ptr @m)
          ret void
        }
    )");

    test.enter("main");

    auto *job = llvm::cast<llvm::LoadInst>(test.instr("main", "job"));
    auto *nolock = llvm::cast<llvm::LoadInst>(test.instr("main", "nolock"));
    auto *peek = llvm::cast<llvm::LoadInst>(test.instr("before", "peek"));
    auto *store0 = test.nthInstr("main", llvm::Instruction::Store, 0);

    // so this is after job->next
    // where we would do next = job->next;
    // unlink would test if the link is actually there to begin with:
    assert(test.own->getUnlinkOf(*job) == store0);

    // then when we try to deref the head ptr after the lock it should be null
    assert(test.own->getUnlinkOf(*nolock) == nullptr);

    assert(test.own->getRootOf(job) == job);

    test.enter("before");

    // then in before fn: store to the cell under the same lock before load
    assert(test.own->getUnlinkOf(*peek) == nullptr);
}

static void test_loop() {
    Fixture test(R"(
        define i32 @main(i1 %c) {
        entry:
          br label %loop
        loop:
          %a = call ptr @malloc(i64 8)
          store i8 1, ptr %a
          store ptr %a, ptr @g
          store i8 2, ptr %a
          br i1 %c, label %loop, label %out
        out:
          ret i32 0
        }
    )");

    auto *store0 = test.nthInstr("main", llvm::Instruction::Store, 0);
    auto *store2 = test.nthInstr("main", llvm::Instruction::Store, 2);

    bool store0_owned = test.own->isOwned(test.p->getInstrId(store0));
    bool store2_owned = test.own->isOwned(test.p->getInstrId(store2));

    assert(store0_owned);
    assert(!store2_owned);
}

static void test_parameters() {
    Fixture test(R"(
        define internal void @keep(ptr %x) {
          store i8 1, ptr %x
          ret void
        }

        define internal void @mixed(ptr %x) {
          store i8 2, ptr %x
          ret void
        }

        define internal void @publish(ptr %x) {
          store ptr %x, ptr @g
          ret void
        }

        define internal void @taken(ptr %x) {
          store i8 3, ptr %x
          ret void
        }

        define internal ptr @worker(ptr %arg) {
          store i8 4, ptr %arg
          ret ptr null
        }

        define i32 @main() {
          %a = call ptr @malloc(i64 8)
          call void @keep(ptr %a)
          
          %b = call ptr @malloc(i64 8)
          call void @mixed(ptr %b)
          
          %gl = load ptr, ptr @g
          call void @mixed(ptr %gl)
          
          %c = call ptr @malloc(i64 8)
          call void @publish(ptr %c)
          
          store i8 2, ptr %c
          
          %tid = alloca i64
          %d = call ptr @malloc(i64 8)
          
          %r = call i32 @pthread_create(ptr %tid, ptr null, ptr @worker, ptr %d)
          store i8 2, ptr %d
          
          store ptr @taken, ptr @g
          ret i32 0
        }
    )");

    auto isOwnedParam = [&](std::string f, std::string arg) {
        return test.own->_parameters.contains(test.arg(f, arg));
    };

    assert(isOwnedParam("keep", "x"));
    assert(!isOwnedParam("mixed", "x"));
    assert(!isOwnedParam("taken", "x"));
    assert(!isOwnedParam("worker", "arg"));

    test.enter("main");
    
    const llvm::StoreInst *afterPublish = llvm::cast<llvm::StoreInst>(test.nthInstr("main", llvm::Instruction::Store, 0));
    const llvm::StoreInst *afterSpawn = llvm::cast<llvm::StoreInst>(test.nthInstr("main", llvm::Instruction::Store, 1));
    const llvm::StoreInst *keep = llvm::cast<llvm::StoreInst>(test.nthInstr("keep", llvm::Instruction::Store, 0));

    assert(!test.own->isOwnedAt(afterPublish->getPointerOperand(), afterPublish));
    assert(!test.own->isOwnedAt(afterSpawn->getPointerOperand(), afterSpawn));
    assert(test.own->isOwned(test.p->getInstrId(keep)));
}

};

int main() {
    OwnershipTest::test_libc();
    OwnershipTest::test_root();
    OwnershipTest::test_groups();
    OwnershipTest::test_reaches();
    OwnershipTest::test_blockers();
    OwnershipTest::test_deque();
    OwnershipTest::test_loop();
    OwnershipTest::test_parameters();
    return 0;
}
