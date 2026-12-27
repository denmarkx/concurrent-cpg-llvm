#pragma once

#include "llvm/ADT/StringRef.h"
#include "llvm/BinaryFormat/Dwarf.h"
#include "llvm/Demangle/Demangle.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/Path.h"
#include "llvm/IR/Metadata.h"

#include <unordered_map>
#include <string>

namespace LLVMDebugUtil {

    inline std::string_view getTagName(const std::unordered_map<llvm::dwarf::Tag, std::string_view> &table, unsigned int tag) {
        auto it = table.find(llvm::dwarf::Tag(tag));
        if (it != table.end())
            return it->second;
        llvm::StringRef n = llvm::dwarf::TagString(tag);
        return n.empty() ? std::string_view("type") : std::string_view(n.data(), n.size());
    }

    // https://llvm.org/docs/LangRef.html#dibasictype
    inline std::string getTypeStr(const llvm::DIType *type) {
        return type ? type->getName().str() : "void";
    }

    // https://llvm.org/docs/LangRef.html#dicompositetype    
    inline std::string getTypeStr(const llvm::DICompositeType *type) {
        static const std::unordered_map<llvm::dwarf::Tag, std::string_view> DwarfTagCompositeString = {
            {llvm::dwarf::Tag::DW_TAG_array_type, "array"},
            {llvm::dwarf::Tag::DW_TAG_class_type, "class"},
            {llvm::dwarf::Tag::DW_TAG_enumeration_type, "enum"},
            {llvm::dwarf::Tag::DW_TAG_structure_type, "struct"},
            {llvm::dwarf::Tag::DW_TAG_union_type, "union"},
            {llvm::dwarf::Tag::DW_TAG_variant, "variant"},
            {llvm::dwarf::Tag::DW_TAG_variant_part, "variant_part"},
        };

        std::string typeString = std::string(getTagName(DwarfTagCompositeString, type->getTag()));
        return typeString + " " + type->getName().str();
    }

    // https://llvm.org/docs/LangRef.html#diderivedtype
    inline std::string getTypeStr(const llvm::DIDerivedType *type) {
        static const std::unordered_map<llvm::dwarf::Tag, std::string_view> DwarfTagDerivedString = {
            {llvm::dwarf::Tag::DW_TAG_member, "member"},
            {llvm::dwarf::Tag::DW_TAG_pointer_type, "*"},
            {llvm::dwarf::Tag::DW_TAG_reference_type, "&"},
            {llvm::dwarf::Tag::DW_TAG_typedef, "typedef"},
            {llvm::dwarf::Tag::DW_TAG_inheritance, "inheritance"},
            {llvm::dwarf::Tag::DW_TAG_ptr_to_member_type, "ptr_to_member"},
            {llvm::dwarf::Tag::DW_TAG_const_type, "const"},
            {llvm::dwarf::Tag::DW_TAG_friend, "friend"},
            {llvm::dwarf::Tag::DW_TAG_volatile_type, "volatile"},
            {llvm::dwarf::Tag::DW_TAG_restrict_type, "restrict"},
            {llvm::dwarf::Tag::DW_TAG_atomic_type, "atomic"},
            {llvm::dwarf::Tag::DW_TAG_immutable_type, "immutable"},
        };

        std::string typeString = "";
        typeString += getTagName(DwarfTagDerivedString, type->getTag());

        // For ptrs and refs, we don't do a space since we use symbols.
        if (type->getTag() != llvm::dwarf::Tag::DW_TAG_pointer_type &&
            type->getTag() != llvm::dwarf::Tag::DW_TAG_reference_type)
            typeString += " ";

        llvm::DIType *baseType = type->getBaseType();
        if (baseType) {
            if (const auto *castTy = llvm::dyn_cast<llvm::DIDerivedType>(baseType)) 
                typeString += getTypeStr(castTy);
            else if (const auto *castTy = llvm::dyn_cast<llvm::DICompositeType>(baseType)) 
                typeString += getTypeStr(castTy);
            else
                typeString += getTypeStr(baseType);
        } else {
            typeString += "void";
        }

        return typeString;
    }

    inline std::string getTypeStr(const llvm::Metadata *metadata) {
        if (!metadata) return "void";

        if (const llvm::DIDerivedType *ty = llvm::dyn_cast<llvm::DIDerivedType>(metadata))
            return getTypeStr(ty);
        else if (const auto *ty = llvm::dyn_cast<llvm::DICompositeType>(metadata)) 
            return getTypeStr(ty);
        else if (const llvm::DIType *ty = llvm::dyn_cast<llvm::DIType>(metadata))
            return getTypeStr(ty);
        return "";
    }

    inline std::string getTypeStrFromArray(llvm::DITypeRefArray typeArray, unsigned int index) {
        if (index >= typeArray->getNumOperands()) return "void";
        return getTypeStr(typeArray->getOperand(index).get());
    }

    inline std::string location(const llvm::DILocation *loc) {
        while (loc && loc->getInlinedAt())
            loc = loc->getInlinedAt();
        if (!loc || !loc->getLine())
            return "";
        return llvm::sys::path::filename(loc->getFilename().str()).str() + ":" +
            std::to_string(loc->getLine());
    }

    inline std::string location(const llvm::Instruction *instr) {
        return instr ? location(instr->getDebugLoc().get()) : "";
    }

    inline std::string location(llvm::StringRef file, unsigned int line) {
        return file.empty() || !line ? "" :
            llvm::sys::path::filename(file).str() + ":" + std::to_string(line);
    }
};

namespace DisplayName {
    // std::sync::mutex::Mutex<T>::lock -> Mutex::lock
    inline std::string function(llvm::StringRef symbol) {
        std::string s = llvm::demangle(symbol.str());
        std::string out = "";

        int depth = 0;
        for (char c : s) {
            if (c == '<') {
                depth++;
                continue;
            }
            if (c == '>') {
                if (depth)
                    depth--;
                continue;
            }
            if (!depth)
                out += c;
        }

        bool callOp = llvm::StringRef(out).contains("operator()");
        if (size_t k=out.find('('); k != std::string::npos && k>0)
            out.resize(k);

        if (callOp)
            out += "()";

        if (size_t k = out.rfind("::h"); k != std::string::npos && out.size()-k == 19)
            out.resize(k);

        if (size_t a = out.rfind("::"); a != std::string::npos && a > 0) {
            if (size_t b = out.rfind("::", a-1); b != std::string::npos)
                out = out.substr(b + 2);
        }

        return out.empty() ? s : out;
    }
}