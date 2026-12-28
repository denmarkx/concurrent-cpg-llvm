#pragma once

#include "llvm/IR/DataLayout.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Operator.h"
#include "llvm/IR/GetElementPtrTypeIterator.h"
#include <numeric>
using namespace llvm;

struct GEPOffset {
    int64_t offset = 0;
    unsigned int stride = 0;
};

struct StepArray {
    uint64_t start = 0;
    uint64_t end = 0;
    uint64_t elem = 0;

    bool known() const {
        return elem != 0;
    }
};

namespace NodeMapUtil {
    using FieldType = llvm::SmallVector<unsigned int, 4>;

    /*
     * Returns boolean indicating if the source element type is an aggregate.
    */
    inline bool isAggregateGEP(const llvm::Value *value) {
        if (const GetElementPtrInst *gep = dyn_cast<GetElementPtrInst>(value))
            return gep->getSourceElementType()->isAggregateType();
        return false;
    }

    /*
     * Given a parameters, attempts to find an instruction within its users that
     * provides information regarding the pointer type and if it's an aggregate.
     * More specifically, it attempts to identify a GEP instruction.
    */
    inline const llvm::Value* findAggregateFromParam(const llvm::Value *param) {
        if (!param->getType()->isPointerTy()) return nullptr;

        // If this is a gep already..or allocas, we return it.
        if (isAggregateGEP(param) || isa<AllocaInst>(param))
            return param;

        // Load instructions are particularly useful:
        if (isa<LoadInst>(param)) {
            // This is only hit when previously itr = users().end.
            // ..so the user, in this case, is the 1st operand.
            return findAggregateFromParam(dyn_cast<LoadInst>(param)->getOperand(0));
        }

        auto itr = std::find_if(param->users().begin(), param->users().end(), [&](const User *user) {
            // I don't think it's important to handle every such case,
            // but if it's a GEP instruction, then that's a smoking gun.
            return
                (
                    isAggregateGEP(user) ||
                    isa<LoadInst>(user)
                );
        });

        if (itr == param->users().end()) return nullptr;
        return *itr;
    }

    /*
     * Walks the DEF-USE graph to attempt to find the underlying type.
    */
    inline llvm::Type* findType(const llvm::Value *value) {
        if (!value) return nullptr;

        // Best case is that this is directly an alloca.
        if (const AllocaInst *alloca = dyn_cast<AllocaInst>(value))
            return alloca->getAllocatedType();

        // Alternatively, a GEP will be useful here:
        if (const GetElementPtrInst *gep = dyn_cast<GetElementPtrInst>(value)) {
            // Since we know that the GEP is the value,
            // we can assume the source type is OK if the pointer offset is 0.
            const ConstantInt *offsetInt = dyn_cast<ConstantInt>(gep->getOperand(1));
            if (offsetInt && offsetInt->getZExtValue() == 0)
                return gep->getSourceElementType();
        }

        // If it's a paremeter, we can walk back users:
        if (const Argument *param = dyn_cast<Argument>(value)) {
            // Prior to doing users, if this is an sret we can figure out the type from that:
            if (param->hasStructRetAttr())
                return param->getParamStructRetType();

            unsigned int argNo = param->getArgNo();
            const Function *f = param->getParent();

            for (const llvm::User *user : f->users()) {
                if (const CallBase *call = dyn_cast<CallBase>(user)) {
                    llvm::Type *type = findType(call->getArgOperand(argNo));
                    if (type) return type;
                }
            }
        }

        for (const llvm::User *user : value->users()) {
            llvm::Type *type = findType(user);
            if (type) return type;
        }

        return nullptr;
    }

    inline void accumlateGEPOffset(const llvm::Value *v, APInt &offset) {
        const llvm::GetElementPtrInst *gep = dyn_cast<llvm::GetElementPtrInst>(v);
        if (!gep) return;

        const llvm::Value *src = gep->getOperand(0);
        if (isa<GetElementPtrInst>(src))
            accumlateGEPOffset(src, offset);
        gep->accumulateConstantOffset(gep->getFunction()->getParent()->getDataLayout(), offset);
    }

    /*
     * Attempts to resolve the indices that this value uses.
    */
    inline FieldType getFields(const llvm::Value *value) {
        if (!value) return {};

        FieldType fields;

        // If we're an alloca, fields = {}.
        if (isa<AllocaInst>(value))
            return {};

        // Global Variable:
        if (const GlobalVariable *global = dyn_cast<GlobalVariable>(value)) {
            if (!global->hasInitializer()) return {};

            const Constant *initializer = global->getInitializer();

            // for an aggregate x, &x = &x[0]
            if (initializer->getType()->isAggregateType())
                return {0};
        }

        // Const Expression:
        else if (const ConstantExpr *cExpr = dyn_cast<ConstantExpr>(value))
            return getFields(cExpr->getAsInstruction());

        // GEP:
        else if (const GetElementPtrInst *gep = dyn_cast<GetElementPtrInst>(value)) {
            fields.reserve(gep->getNumIndices());

            // Pointer offset:
            bool accumulatedOffset = false;
            const llvm::Value *offset = gep->getOperand(1);
            if (const ConstantInt *offsetInt = dyn_cast<ConstantInt>(offset)) {
                if (offsetInt->getZExtValue() > 0) {
                    const llvm::Value *src = gep->getOperand(0);
                    // Theoretically, we should be able to resolve getFields() on the source.
                    auto indices = getFields(gep->getOperand(0));
                    fields.append(indices.begin(), indices.end());

                    // When the pointer offset is > 0, we need to at least make an attempt
                    // to normalize this back into an index-only instruction.
                    // The main problem with this comes from the fact that we need to figure out
                    // the type of the pointer operand (op0)..because it's an opaque ptr.
                    llvm::Type *ptrType = findType(src);

                    // Some instructions will do stuff like use i8 for traversing bytes
                    if (ptrType && ptrType->isAggregateType()) {
                        const DataLayout &layout = gep->getModule()->getDataLayout();

                        // Byte-wise we move sizeof(ptrType)*offsetInt
                        // The main assumption here is that this won't put us
                        // in the middle of the aggregate..non-standard layouts might..
                        APInt offset = APInt(layout.getIndexTypeSizeInBits(gep->getType()), 0);
                        accumlateGEPOffset(gep, offset);

                        accumulatedOffset = true;

                        llvm::Type *checkType = gep->getSourceElementType();

                        // In the event that the srcType does not match the ptrType
                        // ...and the src is NOT a GEP itself, we get indices for offset at root and set fields = {}.
                        if (!isa<GetElementPtrInst>(src) && ptrType != checkType) {
                            checkType = ptrType;
                            fields = {};
                        }

                        auto indices = layout.getGEPIndicesForOffset(checkType, offset);
                        int i = 0;
                        for (const auto &e: indices) {
                            if (fields.empty() && i++ == 0) continue;
                            fields.push_back(e.getZExtValue());
                            i++;
                        }
                    }
                }
            }

            if (!accumulatedOffset) {
                for (unsigned int i=2; i < gep->getNumOperands(); i++) {
                    if (const ConstantInt *index = dyn_cast<ConstantInt>(gep->getOperand(i))) {
                        fields.push_back(index->getZExtValue());
                        continue;
                    }

                    // Another thing here is that this may be an actual SSA value.
                    // ..in which case we can't reliably know the value.
                    // ..TODO: I don't actually know what to do here.
                }
            }
        }

        // Parameter:
        else if (const Argument *param = dyn_cast<Argument>(value)) {
            // The last actual thing I can think of to try is walking the users to find a GEP:
            const llvm::Value *candidate = findAggregateFromParam(param);
            return getFields(candidate);
        }

        return fields;
    }

    /*
     * Returns the number of elements within the current type.
     * Note: This is non-recursive and only returns the top layer.
    */
    inline unsigned int getNumElements(const Type *type) {
        if (type->isStructTy())
            return type->getStructNumElements();
        return type->getArrayNumElements();
    }

    /*
     * Returns current element type given the index.
     * Note: The parameter <i> is unused for arrays.
    */
    inline const Type* getElementType(const Type *type, unsigned int i) {
        if (type->isStructTy())
            return type->getStructElementType(i);
        return type->getArrayElementType();
    };

    /*
     * Returns boolean if the first-class aggregate type (IE: struct or array) contains a pointer.
    */
    inline bool aggregateContainsPointer(const Type* type) {
        if (type->isPtrOrPtrVectorTy()) return true;
        if (type->isArrayTy())
            return aggregateContainsPointer(type->getArrayElementType());
        if (type->isStructTy()) {
            for (unsigned i = 0; i < type->getStructNumElements(); ++i)
                if (aggregateContainsPointer(type->getStructElementType(i))) return true;
        }
        return false;
    }

    inline void populateAggregateFields(const Type* type, const FieldType &fields, SmallVector<FieldType, 4>& allFields) {
        if (!type->isAggregateType()) return;

        for (unsigned int i=0; i < getNumElements(type); i++) {
            FieldType currentFields;
            currentFields.append(fields);
            currentFields.push_back(i);

            const Type *elementType = getElementType(type, i);

            if (elementType->isAggregateType()) {
                populateAggregateFields(elementType, currentFields, allFields);
                continue;
            }

            if (elementType->isPtrOrPtrVectorTy())
                allFields.push_back(currentFields);
        }
    }

    /*
     * Returns vector of field paths for each pointer in a first-class aggregate.
    */
    inline SmallVector<FieldType, 4> getAggregateFields(const Type* type) {
        if (!type->isAggregateType()) return {};

        SmallVector<FieldType, 4> allFields;

        for (unsigned int i=0; i < getNumElements(type); i++) {
            const Type *innerType = getElementType(type, i);

            FieldType fields;
            fields.push_back(i);

            // If the inner is not an agg type, this goes directly in allFields:
            if (!innerType->isAggregateType() && innerType->isPointerTy()) {
                allFields.push_back(fields);
                continue;
            }

            populateAggregateFields(innerType, fields, allFields);
        }

        return allFields;
    }

    inline FieldType nodeFields(const FieldType &path) {
        if (path.size() == 1 && path[0] == 0)
            return {};
        return path;
    }

    inline uint64_t getAggregateOffset(Type *type, const FieldType &path, const DataLayout &layout) {
        uint64_t offset = 0;

        for (unsigned int i : path) {
            if (StructType *st = dyn_cast<StructType>(type)) {
                offset += layout.getStructLayout(st)->getElementOffset(i);
                type = st->getElementType(i);
            } else{
                type = type->getArrayElementType();
                offset += i * layout.getTypeAllocSize(type);
            }
        }

        return offset;
    }

    inline GEPOffset getGEPOffset(const GEPOperator *gep, const DataLayout &layout) {
        GEPOffset result;

        for (auto it = gep_type_begin(gep); it != gep_type_end(gep); it++) {
            if (auto *st = it.getStructTypeOrNull()) {
                unsigned int field = cast<ConstantInt>(it.getOperand())->getZExtValue();
                result.offset += layout.getStructLayout(st)->getElementOffset(field);
                continue;
            }

            uint64_t size = it.getSequentialElementStride(layout);
            if (const ConstantInt *ci = dyn_cast<ConstantInt>(it.getOperand()))
                result.offset += ci->getSExtValue() * int64_t(size);
            else
                result.stride = std::gcd(result.stride, unsigned(size));
        }

        return result;
    }

    inline llvm::SmallVector<GEPOffset, 2> getGEPSteps(const GEPOperator *gep, const DataLayout &layout) {
        llvm::SmallVector<GEPOffset, 2> steps;
        GEPOffset cur;

        for (auto it=gep_type_begin(gep); it != gep_type_end(gep); it++) {
            if (auto *st = it.getStructTypeOrNull()) {
                unsigned int field = cast<ConstantInt>(it.getOperand())->getZExtValue();
                cur.offset += layout.getStructLayout(st)->getElementOffset(field);
                continue;
            }

            uint64_t size = it.getSequentialElementStride(layout);
            if (const ConstantInt *ci = dyn_cast<ConstantInt>(it.getOperand())) {
                cur.offset += ci->getSExtValue() * int64_t(size);
            } else if (cur.stride == 0) {
                cur.stride = unsigned(size);
            } else {
                steps.push_back(cur);
                cur = GEPOffset{0, unsigned(size)};
            }
        }
        steps.push_back(cur);
        return steps;
    }

    /*
     * for each step of getGEPSteps, the array its var idx runs over as {start, end, element size}
     * relative to the ptr the step starts from
    */
    inline llvm::SmallVector<StepArray, 2> getGEPStepArrays(const GEPOperator *gep, const DataLayout &layout) {
        llvm::SmallVector<StepArray, 2> out;
        StepArray curArr;
        int64_t pre = 0;
        bool varSeen = false;
        Type *t = gep->getSourceElementType();
        bool first = true;

        for (auto idx = gep->idx_begin(); idx != gep->idx_end(); ++idx) {
            const auto *ci = dyn_cast<ConstantInt>(idx->get());
            if (first) {
                first = false;
                uint64_t size = layout.getTypeAllocSize(t);
                if (ci)
                    pre += ci->getSExtValue() * int64_t(size);
                else
                    varSeen = true; // this is probably ptr arithmetic..i hope at least
                continue;
            }

            if (auto *st = dyn_cast<StructType>(t)) {
                unsigned field = unsigned(cast<ConstantInt>(idx->get())->getZExtValue());
                if (!varSeen)
                    pre += int64_t(layout.getStructLayout(st)->getElementOffset(field));
                t = st->getElementType(field);
                continue;
            }

            Type *el = nullptr;
            uint64_t n = 0;
            if (auto *at = dyn_cast<ArrayType>(t)) { 
                el = at->getElementType();
                n = at->getNumElements();
            }

            else if (auto *vt = dyn_cast<FixedVectorType>(t)) {
                el = vt->getElementType();
                n = vt->getNumElements();
            }

            else {
                break;
            }

            uint64_t size = layout.getTypeAllocSize(el);
            if (ci) {
                if (!varSeen)
                    pre += ci->getSExtValue() * int64_t(size);
            } else if (!varSeen) {
                varSeen = true;
                if (pre >= 0 && size)
                    curArr = {uint64_t(pre), n ? uint64_t(pre) + size * n : ~uint64_t(0) / 2, size};
            } else {
                out.push_back(curArr);
                curArr = {};
                if (size)
                    curArr = {0, n ? size * n : ~uint64_t(0) / 2, size};
            }
            t = el;
        }
        out.push_back(curArr);
        return out;
    }
};
