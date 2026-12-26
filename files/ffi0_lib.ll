; ModuleID = 'ffi0_lib.ll'
source_filename = "ffi0_lib.e56d46a894d95a92-cgu.0"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx11.0.0"

@_RNvCsjHeuGv6FhDy_8ffi0_lib1x = internal global [8 x i8] zeroinitializer, align 8, !dbg !0
@alloc_012220436fa6c50ccbdde7d222d664d5 = private unnamed_addr constant [12 x i8] c"ffi0_lib.rs\00", align 1
@alloc_c0549e2f8e0b300595b9ac8d48687067 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_012220436fa6c50ccbdde7d222d664d5, [16 x i8] c"\0B\00\00\00\00\00\00\00\05\00\00\00\0E\00\00\00" }>, align 8

; Function Attrs: nounwind
define ptr @worker(ptr %_x) unnamed_addr #0 !dbg !12 {
start:
    #dbg_value(ptr %_x, !18, !DIExpression(), !20)
  %_17 = icmp eq i64 ptrtoint (ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x to i64), 0, !dbg !21
  %_18 = and i1 %_17, true, !dbg !21
  %_19 = xor i1 %_18, true, !dbg !21
  br i1 %_19, label %bb5, label %panic, !dbg !21

bb5:                                              ; preds = %start
  %0 = load i64, ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x, align 8, !dbg !21
  %1 = call { i64, i1 } @llvm.sadd.with.overflow.i64(i64 %0, i64 1), !dbg !21
  %_3.0 = extractvalue { i64, i1 } %1, 0, !dbg !21
  %_3.1 = extractvalue { i64, i1 } %1, 1, !dbg !21
  br i1 %_3.1, label %panic1, label %bb1, !dbg !21

panic:                                            ; preds = %start
  call void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #4, !dbg !21
  unreachable, !dbg !21

bb1:                                              ; preds = %bb5
  %_23 = icmp eq i64 ptrtoint (ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x to i64), 0, !dbg !21
  %_24 = and i1 %_23, true, !dbg !21
  %_25 = xor i1 %_24, true, !dbg !21
  br i1 %_25, label %bb6, label %panic2, !dbg !21

panic1:                                           ; preds = %bb5
  call void @_ZN4core9panicking11panic_const24panic_const_add_overflow17hc9770482551148b1E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #4, !dbg !21
  unreachable, !dbg !21

bb6:                                              ; preds = %bb1
  store i64 %_3.0, ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x, align 8, !dbg !21
  ret ptr null, !dbg !22

panic2:                                           ; preds = %bb1
  call void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #4, !dbg !21
  unreachable, !dbg !21
}

; Function Attrs: cold minsize noinline noreturn nounwind optsize
declare void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8) unnamed_addr #1

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare { i64, i1 } @llvm.sadd.with.overflow.i64(i64, i64) #2

; Function Attrs: cold noinline noreturn nounwind
declare void @_ZN4core9panicking11panic_const24panic_const_add_overflow17hc9770482551148b1E(ptr align 8) unnamed_addr #3

attributes #0 = { nounwind "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #1 = { cold minsize noinline noreturn nounwind optsize "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #2 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #3 = { cold noinline noreturn nounwind "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #4 = { noinline noreturn nounwind }

!llvm.module.flags = !{!5, !6, !7}
!llvm.ident = !{!8}
!llvm.dbg.cu = !{!9}

!0 = !DIGlobalVariableExpression(var: !1, expr: !DIExpression())
!1 = distinct !DIGlobalVariable(name: "x", linkageName: "_RNvCsjHeuGv6FhDy_8ffi0_lib1x", scope: !2, file: !3, line: 1, type: !4, isLocal: true, isDefinition: true, align: 64)
!2 = !DINamespace(name: "ffi0_lib", scope: null)
!3 = !DIFile(filename: "ffi0_lib.rs", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files", checksumkind: CSK_MD5, checksum: "bd212bfbd97d7f1eae1529a4cd0b7eb4")
!4 = !DIBasicType(name: "i64", size: 64, encoding: DW_ATE_signed)
!5 = !{i32 8, !"PIC Level", i32 2}
!6 = !{i32 7, !"Dwarf Version", i32 4}
!7 = !{i32 2, !"Debug Info Version", i32 3}
!8 = !{!"rustc version 1.93.0 (254b59607 2026-01-19)"}
!9 = distinct !DICompileUnit(language: DW_LANG_Rust, file: !10, producer: "clang LLVM (rustc version 1.93.0 (254b59607 2026-01-19))", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, globals: !11, splitDebugInlining: false, nameTableKind: None)
!10 = !DIFile(filename: "ffi0_lib.rs/@/ffi0_lib.e56d46a894d95a92-cgu.0", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files")
!11 = !{!0}
!12 = distinct !DISubprogram(name: "worker", scope: !2, file: !3, line: 4, type: !13, scopeLine: 4, flags: DIFlagPrototyped, spFlags: DISPFlagDefinition, unit: !9, templateParams: !19, retainedNodes: !17)
!13 = !DISubroutineType(types: !14)
!14 = !{!15, !15}
!15 = !DIDerivedType(tag: DW_TAG_pointer_type, name: "*mut u8", baseType: !16, size: 64, align: 64, dwarfAddressSpace: 0)
!16 = !DIBasicType(name: "u8", size: 8, encoding: DW_ATE_unsigned)
!17 = !{!18}
!18 = !DILocalVariable(name: "_x", arg: 1, scope: !12, file: !3, line: 4, type: !15)
!19 = !{}
!20 = !DILocation(line: 0, scope: !12)
!21 = !DILocation(line: 5, column: 14, scope: !12)
!22 = !DILocation(line: 7, column: 2, scope: !12)
