; ModuleID = 'llvm-link'
source_filename = "llvm-link"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx15.2.0"

@_RNvCsjHeuGv6FhDy_8ffi0_lib1x = internal global [8 x i8] zeroinitializer, align 8, !dbg !0
@alloc_012220436fa6c50ccbdde7d222d664d5 = private unnamed_addr constant [12 x i8] c"ffi0_lib.rs\00", align 1
@alloc_c0549e2f8e0b300595b9ac8d48687067 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_012220436fa6c50ccbdde7d222d664d5, [16 x i8] c"\0B\00\00\00\00\00\00\00\05\00\00\00\0E\00\00\00" }>, align 8

; Function Attrs: noinline nounwind ssp uwtable(sync)
define i32 @main() #0 !dbg !21 {
  %1 = alloca ptr, align 8
  %2 = alloca ptr, align 8
    #dbg_declare(ptr %1, !26, !DIExpression(), !51)
    #dbg_declare(ptr %2, !52, !DIExpression(), !53)
  %3 = call i32 @pthread_create(ptr noundef %1, ptr noundef null, ptr noundef @worker, ptr noundef null), !dbg !54
  %4 = call i32 @pthread_create(ptr noundef %2, ptr noundef null, ptr noundef @worker, ptr noundef null), !dbg !55
  %5 = load ptr, ptr %1, align 8, !dbg !56
  %6 = call i32 @"\01_pthread_join"(ptr noundef %5, ptr noundef null), !dbg !57
  %7 = load ptr, ptr %2, align 8, !dbg !58
  %8 = call i32 @"\01_pthread_join"(ptr noundef %7, ptr noundef null), !dbg !59
  ret i32 0, !dbg !60
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #1

declare i32 @"\01_pthread_join"(ptr noundef, ptr noundef) #1

; Function Attrs: nounwind
define ptr @worker(ptr %_x) #2 !dbg !61 {
start:
    #dbg_value(ptr %_x, !67, !DIExpression(), !68)
  %_17 = icmp eq i64 ptrtoint (ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x to i64), 0, !dbg !69
  %_18 = and i1 %_17, true, !dbg !69
  %_19 = xor i1 %_18, true, !dbg !69
  br i1 %_19, label %bb5, label %panic, !dbg !69

bb5:                                              ; preds = %start
  %0 = load i64, ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x, align 8, !dbg !69
  %1 = call { i64, i1 } @llvm.sadd.with.overflow.i64(i64 %0, i64 1), !dbg !69
  %_3.0 = extractvalue { i64, i1 } %1, 0, !dbg !69
  %_3.1 = extractvalue { i64, i1 } %1, 1, !dbg !69
  br i1 %_3.1, label %panic1, label %bb1, !dbg !69

panic:                                            ; preds = %start
  call void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #6, !dbg !69
  unreachable, !dbg !69

bb1:                                              ; preds = %bb5
  %_23 = icmp eq i64 ptrtoint (ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x to i64), 0, !dbg !69
  %_24 = and i1 %_23, true, !dbg !69
  %_25 = xor i1 %_24, true, !dbg !69
  br i1 %_25, label %bb6, label %panic2, !dbg !69

panic1:                                           ; preds = %bb5
  call void @_ZN4core9panicking11panic_const24panic_const_add_overflow17hc9770482551148b1E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #6, !dbg !69
  unreachable, !dbg !69

bb6:                                              ; preds = %bb1
  store i64 %_3.0, ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x, align 8, !dbg !69
  ret ptr null, !dbg !70

panic2:                                           ; preds = %bb1
  call void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #6, !dbg !69
  unreachable, !dbg !69
}

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare { i64, i1 } @llvm.sadd.with.overflow.i64(i64, i64) #3

; Function Attrs: cold minsize noinline noreturn nounwind optsize
declare void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8) unnamed_addr #4

; Function Attrs: cold noinline noreturn nounwind
declare void @_ZN4core9panicking11panic_const24panic_const_add_overflow17hc9770482551148b1E(ptr align 8) unnamed_addr #5

attributes #0 = { noinline nounwind ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #1 = { "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #2 = { nounwind "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #3 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #4 = { cold minsize noinline noreturn nounwind optsize "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #5 = { cold noinline noreturn nounwind "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #6 = { noinline noreturn nounwind }

!llvm.dbg.cu = !{!5, !9}
!llvm.ident = !{!12, !13}
!llvm.module.flags = !{!14, !15, !16, !17, !18, !19, !20}

!0 = !DIGlobalVariableExpression(var: !1, expr: !DIExpression())
!1 = distinct !DIGlobalVariable(name: "x", linkageName: "_RNvCsjHeuGv6FhDy_8ffi0_lib1x", scope: !2, file: !3, line: 1, type: !4, isLocal: true, isDefinition: true, align: 64)
!2 = !DINamespace(name: "ffi0_lib", scope: null)
!3 = !DIFile(filename: "ffi0_lib.rs", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files", checksumkind: CSK_MD5, checksum: "bd212bfbd97d7f1eae1529a4cd0b7eb4")
!4 = !DIBasicType(name: "i64", size: 64, encoding: DW_ATE_signed)
!5 = distinct !DICompileUnit(language: DW_LANG_C11, file: !6, producer: "Homebrew clang version 21.1.8", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, retainedTypes: !7, splitDebugInlining: false, nameTableKind: Apple, sysroot: "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk", sdk: "MacOSX.sdk")
!6 = !DIFile(filename: "ffi0_main.c", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files", checksumkind: CSK_MD5, checksum: "8f5eb0f5edc6bdc440a616958785bf77")
!7 = !{!8}
!8 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: null, size: 64)
!9 = distinct !DICompileUnit(language: DW_LANG_Rust, file: !10, producer: "clang LLVM (rustc version 1.93.0 (254b59607 2026-01-19))", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, globals: !11, splitDebugInlining: false, nameTableKind: None)
!10 = !DIFile(filename: "ffi0_lib.rs/@/ffi0_lib.e56d46a894d95a92-cgu.0", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files")
!11 = !{!0}
!12 = !{!"Homebrew clang version 21.1.8"}
!13 = !{!"rustc version 1.93.0 (254b59607 2026-01-19)"}
!14 = !{i32 2, !"SDK Version", [2 x i32] [i32 15, i32 2]}
!15 = !{i32 7, !"Dwarf Version", i32 5}
!16 = !{i32 2, !"Debug Info Version", i32 3}
!17 = !{i32 1, !"wchar_size", i32 4}
!18 = !{i32 8, !"PIC Level", i32 2}
!19 = !{i32 7, !"uwtable", i32 1}
!20 = !{i32 7, !"frame-pointer", i32 1}
!21 = distinct !DISubprogram(name: "main", scope: !6, file: !6, line: 5, type: !22, scopeLine: 5, spFlags: DISPFlagDefinition, unit: !5, retainedNodes: !25)
!22 = !DISubroutineType(types: !23)
!23 = !{!24}
!24 = !DIBasicType(name: "int", size: 32, encoding: DW_ATE_signed)
!25 = !{}
!26 = !DILocalVariable(name: "t1", scope: !21, file: !6, line: 6, type: !27)
!27 = !DIDerivedType(tag: DW_TAG_typedef, name: "pthread_t", file: !28, line: 31, baseType: !29)
!28 = !DIFile(filename: "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/sys/_pthread/_pthread_t.h", directory: "", checksumkind: CSK_MD5, checksum: "086fc6d7dc3c67fdb87e7376555dcfd7")
!29 = !DIDerivedType(tag: DW_TAG_typedef, name: "__darwin_pthread_t", file: !30, line: 118, baseType: !31)
!30 = !DIFile(filename: "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/sys/_pthread/_pthread_types.h", directory: "", checksumkind: CSK_MD5, checksum: "4e2ea0e1af95894da0a6030a21a8ebee")
!31 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !32, size: 64)
!32 = distinct !DICompositeType(tag: DW_TAG_structure_type, name: "_opaque_pthread_t", file: !30, line: 103, size: 65536, elements: !33)
!33 = !{!34, !36, !46}
!34 = !DIDerivedType(tag: DW_TAG_member, name: "__sig", scope: !32, file: !30, line: 104, baseType: !35, size: 64)
!35 = !DIBasicType(name: "long", size: 64, encoding: DW_ATE_signed)
!36 = !DIDerivedType(tag: DW_TAG_member, name: "__cleanup_stack", scope: !32, file: !30, line: 105, baseType: !37, size: 64, offset: 64)
!37 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !38, size: 64)
!38 = distinct !DICompositeType(tag: DW_TAG_structure_type, name: "__darwin_pthread_handler_rec", file: !30, line: 57, size: 192, elements: !39)
!39 = !{!40, !44, !45}
!40 = !DIDerivedType(tag: DW_TAG_member, name: "__routine", scope: !38, file: !30, line: 58, baseType: !41, size: 64)
!41 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !42, size: 64)
!42 = !DISubroutineType(types: !43)
!43 = !{null, !8}
!44 = !DIDerivedType(tag: DW_TAG_member, name: "__arg", scope: !38, file: !30, line: 59, baseType: !8, size: 64, offset: 64)
!45 = !DIDerivedType(tag: DW_TAG_member, name: "__next", scope: !38, file: !30, line: 60, baseType: !37, size: 64, offset: 128)
!46 = !DIDerivedType(tag: DW_TAG_member, name: "__opaque", scope: !32, file: !30, line: 106, baseType: !47, size: 65408, offset: 128)
!47 = !DICompositeType(tag: DW_TAG_array_type, baseType: !48, size: 65408, elements: !49)
!48 = !DIBasicType(name: "char", size: 8, encoding: DW_ATE_signed_char)
!49 = !{!50}
!50 = !DISubrange(count: 8176)
!51 = !DILocation(line: 6, column: 15, scope: !21)
!52 = !DILocalVariable(name: "t2", scope: !21, file: !6, line: 7, type: !27)
!53 = !DILocation(line: 7, column: 15, scope: !21)
!54 = !DILocation(line: 9, column: 5, scope: !21)
!55 = !DILocation(line: 10, column: 5, scope: !21)
!56 = !DILocation(line: 11, column: 18, scope: !21)
!57 = !DILocation(line: 11, column: 5, scope: !21)
!58 = !DILocation(line: 12, column: 18, scope: !21)
!59 = !DILocation(line: 12, column: 5, scope: !21)
!60 = !DILocation(line: 13, column: 1, scope: !21)
!61 = distinct !DISubprogram(name: "worker", scope: !2, file: !3, line: 4, type: !62, scopeLine: 4, flags: DIFlagPrototyped, spFlags: DISPFlagDefinition, unit: !9, templateParams: !25, retainedNodes: !66)
!62 = !DISubroutineType(types: !63)
!63 = !{!64, !64}
!64 = !DIDerivedType(tag: DW_TAG_pointer_type, name: "*mut u8", baseType: !65, size: 64, align: 64, dwarfAddressSpace: 0)
!65 = !DIBasicType(name: "u8", size: 8, encoding: DW_ATE_unsigned)
!66 = !{!67}
!67 = !DILocalVariable(name: "_x", arg: 1, scope: !61, file: !3, line: 4, type: !64)
!68 = !DILocation(line: 0, scope: !61)
!69 = !DILocation(line: 5, column: 14, scope: !61)
!70 = !DILocation(line: 7, column: 2, scope: !61)
