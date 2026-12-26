; ModuleID = 'ffi0_main.ll'
source_filename = "ffi0_main.c"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx15.2.0"

; Function Attrs: noinline nounwind ssp uwtable(sync)
define i32 @main() #0 !dbg !12 {
  %1 = alloca ptr, align 8
  %2 = alloca ptr, align 8
    #dbg_declare(ptr %1, !17, !DIExpression(), !42)
    #dbg_declare(ptr %2, !43, !DIExpression(), !44)
  %3 = call i32 @pthread_create(ptr noundef %1, ptr noundef null, ptr noundef @worker, ptr noundef null), !dbg !45
  %4 = call i32 @pthread_create(ptr noundef %2, ptr noundef null, ptr noundef @worker, ptr noundef null), !dbg !46
  %5 = load ptr, ptr %1, align 8, !dbg !47
  %6 = call i32 @"\01_pthread_join"(ptr noundef %5, ptr noundef null), !dbg !48
  %7 = load ptr, ptr %2, align 8, !dbg !49
  %8 = call i32 @"\01_pthread_join"(ptr noundef %7, ptr noundef null), !dbg !50
  ret i32 0, !dbg !51
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #1

declare ptr @worker(ptr noundef) #1

declare i32 @"\01_pthread_join"(ptr noundef, ptr noundef) #1

attributes #0 = { noinline nounwind ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #1 = { "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }

!llvm.module.flags = !{!0, !1, !2, !3, !4, !5, !6}
!llvm.dbg.cu = !{!7}
!llvm.ident = !{!11}

!0 = !{i32 2, !"SDK Version", [2 x i32] [i32 15, i32 2]}
!1 = !{i32 7, !"Dwarf Version", i32 5}
!2 = !{i32 2, !"Debug Info Version", i32 3}
!3 = !{i32 1, !"wchar_size", i32 4}
!4 = !{i32 8, !"PIC Level", i32 2}
!5 = !{i32 7, !"uwtable", i32 1}
!6 = !{i32 7, !"frame-pointer", i32 1}
!7 = distinct !DICompileUnit(language: DW_LANG_C11, file: !8, producer: "Homebrew clang version 21.1.8", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, retainedTypes: !9, splitDebugInlining: false, nameTableKind: Apple, sysroot: "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk", sdk: "MacOSX.sdk")
!8 = !DIFile(filename: "ffi0_main.c", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files", checksumkind: CSK_MD5, checksum: "8f5eb0f5edc6bdc440a616958785bf77")
!9 = !{!10}
!10 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: null, size: 64)
!11 = !{!"Homebrew clang version 21.1.8"}
!12 = distinct !DISubprogram(name: "main", scope: !8, file: !8, line: 5, type: !13, scopeLine: 5, spFlags: DISPFlagDefinition, unit: !7, retainedNodes: !16)
!13 = !DISubroutineType(types: !14)
!14 = !{!15}
!15 = !DIBasicType(name: "int", size: 32, encoding: DW_ATE_signed)
!16 = !{}
!17 = !DILocalVariable(name: "t1", scope: !12, file: !8, line: 6, type: !18)
!18 = !DIDerivedType(tag: DW_TAG_typedef, name: "pthread_t", file: !19, line: 31, baseType: !20)
!19 = !DIFile(filename: "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/sys/_pthread/_pthread_t.h", directory: "", checksumkind: CSK_MD5, checksum: "086fc6d7dc3c67fdb87e7376555dcfd7")
!20 = !DIDerivedType(tag: DW_TAG_typedef, name: "__darwin_pthread_t", file: !21, line: 118, baseType: !22)
!21 = !DIFile(filename: "/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/sys/_pthread/_pthread_types.h", directory: "", checksumkind: CSK_MD5, checksum: "4e2ea0e1af95894da0a6030a21a8ebee")
!22 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !23, size: 64)
!23 = distinct !DICompositeType(tag: DW_TAG_structure_type, name: "_opaque_pthread_t", file: !21, line: 103, size: 65536, elements: !24)
!24 = !{!25, !27, !37}
!25 = !DIDerivedType(tag: DW_TAG_member, name: "__sig", scope: !23, file: !21, line: 104, baseType: !26, size: 64)
!26 = !DIBasicType(name: "long", size: 64, encoding: DW_ATE_signed)
!27 = !DIDerivedType(tag: DW_TAG_member, name: "__cleanup_stack", scope: !23, file: !21, line: 105, baseType: !28, size: 64, offset: 64)
!28 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !29, size: 64)
!29 = distinct !DICompositeType(tag: DW_TAG_structure_type, name: "__darwin_pthread_handler_rec", file: !21, line: 57, size: 192, elements: !30)
!30 = !{!31, !35, !36}
!31 = !DIDerivedType(tag: DW_TAG_member, name: "__routine", scope: !29, file: !21, line: 58, baseType: !32, size: 64)
!32 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !33, size: 64)
!33 = !DISubroutineType(types: !34)
!34 = !{null, !10}
!35 = !DIDerivedType(tag: DW_TAG_member, name: "__arg", scope: !29, file: !21, line: 59, baseType: !10, size: 64, offset: 64)
!36 = !DIDerivedType(tag: DW_TAG_member, name: "__next", scope: !29, file: !21, line: 60, baseType: !28, size: 64, offset: 128)
!37 = !DIDerivedType(tag: DW_TAG_member, name: "__opaque", scope: !23, file: !21, line: 106, baseType: !38, size: 65408, offset: 128)
!38 = !DICompositeType(tag: DW_TAG_array_type, baseType: !39, size: 65408, elements: !40)
!39 = !DIBasicType(name: "char", size: 8, encoding: DW_ATE_signed_char)
!40 = !{!41}
!41 = !DISubrange(count: 8176)
!42 = !DILocation(line: 6, column: 15, scope: !12)
!43 = !DILocalVariable(name: "t2", scope: !12, file: !8, line: 7, type: !18)
!44 = !DILocation(line: 7, column: 15, scope: !12)
!45 = !DILocation(line: 9, column: 5, scope: !12)
!46 = !DILocation(line: 10, column: 5, scope: !12)
!47 = !DILocation(line: 11, column: 18, scope: !12)
!48 = !DILocation(line: 11, column: 5, scope: !12)
!49 = !DILocation(line: 12, column: 18, scope: !12)
!50 = !DILocation(line: 12, column: 5, scope: !12)
!51 = !DILocation(line: 13, column: 1, scope: !12)
