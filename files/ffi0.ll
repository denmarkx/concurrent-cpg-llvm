; ModuleID = 'llvm-link'
source_filename = "llvm-link"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx15.2.0"

@_RNvCsjHeuGv6FhDy_8ffi0_lib1x = internal global [8 x i8] zeroinitializer, align 8, !dbg !0
@alloc_012220436fa6c50ccbdde7d222d664d5 = private unnamed_addr constant [12 x i8] c"ffi0_lib.rs\00", align 1
@alloc_c0549e2f8e0b300595b9ac8d48687067 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_012220436fa6c50ccbdde7d222d664d5, [16 x i8] c"\0B\00\00\00\00\00\00\00\05\00\00\00\0E\00\00\00" }>, align 8

; Function Attrs: noinline nounwind ssp uwtable(sync)
define i32 @main() #0 {
  %1 = alloca ptr, align 8
  %2 = alloca ptr, align 8
  %3 = call i32 @pthread_create(ptr noundef %1, ptr noundef null, ptr noundef @worker, ptr noundef null)
  %4 = call i32 @pthread_create(ptr noundef %2, ptr noundef null, ptr noundef @worker, ptr noundef null)
  %5 = load ptr, ptr %1, align 8
  %6 = call i32 @"\01_pthread_join"(ptr noundef %5, ptr noundef null)
  %7 = load ptr, ptr %2, align 8
  %8 = call i32 @"\01_pthread_join"(ptr noundef %7, ptr noundef null)
  ret i32 0
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #1

declare i32 @"\01_pthread_join"(ptr noundef, ptr noundef) #1

; Function Attrs: nounwind
define ptr @worker(ptr %_x) #2 !dbg !17 {
start:
    #dbg_value(ptr %_x, !23, !DIExpression(), !25)
  %_17 = icmp eq i64 ptrtoint (ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x to i64), 0, !dbg !26
  %_18 = and i1 %_17, true, !dbg !26
  %_19 = xor i1 %_18, true, !dbg !26
  br i1 %_19, label %bb5, label %panic, !dbg !26

bb5:                                              ; preds = %start
  %0 = load i64, ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x, align 8, !dbg !26
  %1 = call { i64, i1 } @llvm.sadd.with.overflow.i64(i64 %0, i64 1), !dbg !26
  %_3.0 = extractvalue { i64, i1 } %1, 0, !dbg !26
  %_3.1 = extractvalue { i64, i1 } %1, 1, !dbg !26
  br i1 %_3.1, label %panic1, label %bb1, !dbg !26

panic:                                            ; preds = %start
  call void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #6, !dbg !26
  unreachable, !dbg !26

bb1:                                              ; preds = %bb5
  %_23 = icmp eq i64 ptrtoint (ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x to i64), 0, !dbg !26
  %_24 = and i1 %_23, true, !dbg !26
  %_25 = xor i1 %_24, true, !dbg !26
  br i1 %_25, label %bb6, label %panic2, !dbg !26

panic1:                                           ; preds = %bb5
  call void @_ZN4core9panicking11panic_const24panic_const_add_overflow17hc9770482551148b1E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #6, !dbg !26
  unreachable, !dbg !26

bb6:                                              ; preds = %bb1
  store i64 %_3.0, ptr @_RNvCsjHeuGv6FhDy_8ffi0_lib1x, align 8, !dbg !26
  ret ptr null, !dbg !27

panic2:                                           ; preds = %bb1
  call void @_ZN4core9panicking30panic_null_pointer_dereference17h00a2ee1256c98d21E(ptr align 8 @alloc_c0549e2f8e0b300595b9ac8d48687067) #6, !dbg !26
  unreachable, !dbg !26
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

!llvm.ident = !{!5, !6}
!llvm.module.flags = !{!7, !8, !9, !10, !11, !12, !13}
!llvm.dbg.cu = !{!14}

!0 = !DIGlobalVariableExpression(var: !1, expr: !DIExpression())
!1 = distinct !DIGlobalVariable(name: "x", linkageName: "_RNvCsjHeuGv6FhDy_8ffi0_lib1x", scope: !2, file: !3, line: 1, type: !4, isLocal: true, isDefinition: true, align: 64)
!2 = !DINamespace(name: "ffi0_lib", scope: null)
!3 = !DIFile(filename: "ffi0_lib.rs", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files", checksumkind: CSK_MD5, checksum: "bd212bfbd97d7f1eae1529a4cd0b7eb4")
!4 = !DIBasicType(name: "i64", size: 64, encoding: DW_ATE_signed)
!5 = !{!"Homebrew clang version 21.1.8"}
!6 = !{!"rustc version 1.93.0 (254b59607 2026-01-19)"}
!7 = !{i32 2, !"SDK Version", [2 x i32] [i32 15, i32 2]}
!8 = !{i32 1, !"wchar_size", i32 4}
!9 = !{i32 8, !"PIC Level", i32 2}
!10 = !{i32 7, !"uwtable", i32 1}
!11 = !{i32 7, !"frame-pointer", i32 1}
!12 = !{i32 7, !"Dwarf Version", i32 4}
!13 = !{i32 2, !"Debug Info Version", i32 3}
!14 = distinct !DICompileUnit(language: DW_LANG_Rust, file: !15, producer: "clang LLVM (rustc version 1.93.0 (254b59607 2026-01-19))", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, globals: !16, splitDebugInlining: false, nameTableKind: None)
!15 = !DIFile(filename: "ffi0_lib.rs/@/ffi0_lib.e56d46a894d95a92-cgu.0", directory: "/Users/mark/Desktop/concurrent-cpg-llvm/files")
!16 = !{!0}
!17 = distinct !DISubprogram(name: "worker", scope: !2, file: !3, line: 4, type: !18, scopeLine: 4, flags: DIFlagPrototyped, spFlags: DISPFlagDefinition, unit: !14, templateParams: !24, retainedNodes: !22)
!18 = !DISubroutineType(types: !19)
!19 = !{!20, !20}
!20 = !DIDerivedType(tag: DW_TAG_pointer_type, name: "*mut u8", baseType: !21, size: 64, align: 64, dwarfAddressSpace: 0)
!21 = !DIBasicType(name: "u8", size: 8, encoding: DW_ATE_unsigned)
!22 = !{!23}
!23 = !DILocalVariable(name: "_x", arg: 1, scope: !17, file: !3, line: 4, type: !20)
!24 = !{}
!25 = !DILocation(line: 0, scope: !17)
!26 = !DILocation(line: 5, column: 14, scope: !17)
!27 = !DILocation(line: 7, column: 2, scope: !17)
