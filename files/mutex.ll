; ModuleID = 'mutex.ll'
source_filename = "mutex.5a6403254d4d017a-cgu.0"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx11.0.0"

%"core::sync::atomic::AtomicUsize" = type { i64 }

@vtable.0 = private unnamed_addr constant <{ [24 x i8], ptr, ptr, ptr }> <{ [24 x i8] c"\00\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN4core3ops8function6FnOnce40call_once$u7b$$u7b$vtable.shim$u7d$$u7d$17ha72aeeb91f230513E", ptr @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17he8346d18f6a9298cE", ptr @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17he8346d18f6a9298cE" }>, align 8
@anon.24c74fde488f028b343b9c458dee259d.0 = private unnamed_addr constant [64 x i8] c"\A7\AB\AA2\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00", align 8
@alloc_9cb81a6399061474d62b21ccf7a92e17 = private unnamed_addr constant [79 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/ptr/unique.rs\00", align 1
@alloc_f3e0677e290b352e2bbf29c71c865d8b = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_9cb81a6399061474d62b21ccf7a92e17, [16 x i8] c"N\00\00\00\00\00\00\00Y\00\00\00$\00\00\00" }>, align 8
@_ZN3std9panicking11panic_count18GLOBAL_PANIC_COUNT17h62e5a1aa30f496cbE = external global %"core::sync::atomic::AtomicUsize"
@alloc_560a59ed819b9d9a5841f6e731c4c8e5 = private unnamed_addr constant [210 x i8] c"unsafe precondition(s) violated: NonNull::new_unchecked requires that the pointer is non-null\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@alloc_9cd20c3e415f4d39f0ceb012cb758628 = private unnamed_addr constant [40 x i8] c"there is no such thing as a release load", align 1
@alloc_f0889a7f9d30a79b1d0f26b286cf0d9b = private unnamed_addr constant [80 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/sync/atomic.rs\00", align 1
@alloc_961d418aac11e76e9307faf11b17fd21 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00\AC\0F\00\00\18\00\00\00" }>, align 8
@alloc_96ab912d0054b46da785b206a96c9a45 = private unnamed_addr constant [49 x i8] c"there is no such thing as an acquire-release load", align 1
@alloc_848439f66545cab3303228428017b23c = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00\AD\0F\00\00\17\00\00\00" }>, align 8
@alloc_bf39103a6db665396aab4632362d9353 = private unnamed_addr constant [42 x i8] c"there is no such thing as an acquire store", align 1
@alloc_63e6fa47fa86635e6c569f70886339d1 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00\9D\0F\00\00\18\00\00\00" }>, align 8
@alloc_00c0bce0fa6327f8ec8e69d6d765d508 = private unnamed_addr constant [50 x i8] c"there is no such thing as an acquire-release store", align 1
@alloc_5db69d1c190c806d1f3be362cddf73a4 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00\9E\0F\00\00\17\00\00\00" }>, align 8
@alloc_5a43f8d94dd4505c1dba43832ce73af8 = private unnamed_addr constant [52 x i8] c"there is no such thing as a release failure ordering", align 1
@alloc_8d2b0abefdf7931aa4c0ed4b0e1d7f99 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00\22\10\00\00\1D\00\00\00" }>, align 8
@alloc_7adef5546d83b439c7829602020737c6 = private unnamed_addr constant [61 x i8] c"there is no such thing as an acquire-release failure ordering", align 1
@alloc_33ad646fd40017a51d91e987c4b89149 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00!\10\00\00\1C\00\00\00" }>, align 8
@alloc_1be5ea12ba708d9a11b6e93a7d387a75 = private unnamed_addr constant [281 x i8] c"unsafe precondition(s) violated: Layout::from_size_align_unchecked requires that align is a power of 2 and the rounded-up allocation size does not exceed isize::MAX\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@vtable.1 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @"_ZN4core3ptr106drop_in_place$LT$std..sync..poison..PoisonError$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$$GT$17h10f6d48ff3d8a13dE", [16 x i8] c"\10\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN76_$LT$std..sync..poison..PoisonError$LT$T$GT$$u20$as$u20$core..fmt..Debug$GT$3fmt17h53faa4b584b86e72E" }>, align 8
@alloc_00ae4b301f7fab8ac9617c03fcbd7274 = private unnamed_addr constant [43 x i8] c"called `Result::unwrap()` on an `Err` value", align 1
@alloc_51818eeb3ef2d0605a9573310f07fb44 = private unnamed_addr constant [75 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/alloc/src/alloc.rs\00", align 1
@alloc_3bbdea8d157d20efad4ca5c7a5233d29 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_51818eeb3ef2d0605a9573310f07fb44, [16 x i8] c"J\00\00\00\00\00\00\00_\01\00\00\1B\00\00\00" }>, align 8
@alloc_3c10d07aaf1acec7ae34910d88c68827 = private unnamed_addr constant [81 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/ptr/non_null.rs\00", align 1
@alloc_83e24cd34ddc112099fb30d06ec7ddc6 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_3c10d07aaf1acec7ae34910d88c68827, [16 x i8] c"P\00\00\00\00\00\00\00\8E\05\00\00\12\00\00\00" }>, align 8
@alloc_0d888cb02b73915492fe13f33187a5e6 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_3c10d07aaf1acec7ae34910d88c68827, [16 x i8] c"P\00\00\00\00\00\00\00\11\01\00\00\1B\00\00\00" }>, align 8
@anon.24c74fde488f028b343b9c458dee259d.1 = private unnamed_addr constant <{ [8 x i8], [8 x i8] }> <{ [8 x i8] zeroinitializer, [8 x i8] undef }>, align 8
@alloc_ecf0a4f383cc449f1bcde1dac58345f0 = private unnamed_addr constant [9 x i8] c"mutex.rs\00", align 1
@alloc_4bba274272760ff6daafc739fb9adee0 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_ecf0a4f383cc449f1bcde1dac58345f0, [16 x i8] c"\08\00\00\00\00\00\00\00\06\00\00\00\22\00\00\00" }>, align 8
@alloc_b3df3a545283e1c103669c0f450a310a = private unnamed_addr constant [81 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/alloc/layout.rs\00", align 1
@alloc_871683adb80b56bbf08e28db80245617 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_b3df3a545283e1c103669c0f450a310a, [16 x i8] c"P\00\00\00\00\00\00\00\D2\00\00\00\12\00\00\00" }>, align 8
@alloc_8e2410b80645266732854088d21653bc = private unnamed_addr constant [11 x i8] c"PoisonError", align 1

; Function Attrs: uwtable
define hidden i64 @_ZN3std2rt10lang_start17ha83197ee3c1f1883E(ptr %main, i64 %argc, ptr %argv, i8 %sigpipe) unnamed_addr #0 {
start:
  %_7 = alloca [8 x i8], align 8
  store ptr %main, ptr %_7, align 8
  %_0 = call i64 @_ZN3std2rt19lang_start_internal17h0662b076b027b010E(ptr nonnull align 1 %_7, ptr align 8 @vtable.0, i64 %argc, ptr %argv, i8 %sigpipe)
  ret i64 %_0
}

; Function Attrs: inlinehint uwtable
define internal range(i32 0, 256) i32 @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17he8346d18f6a9298cE"(ptr align 8 %_1) unnamed_addr #1 {
start:
  %_4 = load ptr, ptr %_1, align 8
  call fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h56ff68a8d5e61d4cE(ptr %_4) #16
  %self = call fastcc i8 @"_ZN54_$LT$$LP$$RP$$u20$as$u20$std..process..Termination$GT$6report17hc1db8daec5c32c4eE"() #17
  %_0 = zext i8 %self to i32
  ret i32 %_0
}

; Function Attrs: inlinehint uwtable
define internal fastcc align 8 ptr @"_ZN3std3sys4sync5mutex7pthread5Mutex3get28_$u7b$$u7b$closure$u7d$$u7d$17hee19cf72541d3ff4E"() unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %1 = alloca [16 x i8], align 8
  %_7 = alloca [64 x i8], align 8
  %x = alloca [64 x i8], align 8
  %pal = alloca [8 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 8 %_7, ptr align 8 @anon.24c74fde488f028b343b9c458dee259d.0, i64 64, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 8 %x, ptr nonnull align 8 %_7, i64 64, i1 false)
  %_2.i = invoke fastcc ptr @_ZN5alloc5alloc15exchange_malloc17ha0de703d1755c029E(i64 64, i64 8)
          to label %"_ZN5alloc5boxed12Box$LT$T$GT$3new17hcf4e38c72ec61ff8E.exit" unwind label %cleanup.i

cleanup.i:                                        ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds nuw i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  invoke fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$17he203202c998fc0a5E"(ptr nonnull align 8 %x) #18
          to label %bb3.i unwind label %terminate.i

terminate.i:                                      ; preds = %cleanup.i
  %6 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() #19
  unreachable

common.resume:                                    ; preds = %bb3, %bb3.i
  %common.resume.op = phi { ptr, i32 } [ %10, %bb3.i ], [ %19, %bb3 ]
  resume { ptr, i32 } %common.resume.op

bb3.i:                                            ; preds = %cleanup.i
  %7 = load ptr, ptr %0, align 8
  %8 = load i32, ptr %5, align 8
  %9 = insertvalue { ptr, i32 } poison, ptr %7, 0
  %10 = insertvalue { ptr, i32 } %9, i32 %8, 1
  br label %common.resume

"_ZN5alloc5boxed12Box$LT$T$GT$3new17hcf4e38c72ec61ff8E.exit": ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2.i, ptr nonnull align 8 %x, i64 64, i1 false)
  store ptr %_2.i, ptr %pal, align 8
  invoke void @_ZN3std3sys3pal4unix4sync5mutex5Mutex4init17ha789dcd9cd89f57cE(ptr nonnull align 8 %_2.i)
          to label %bb1 unwind label %cleanup

cleanup:                                          ; preds = %"_ZN5alloc5boxed12Box$LT$T$GT$3new17hcf4e38c72ec61ff8E.exit"
  %11 = landingpad { ptr, i32 }
          cleanup
  %12 = extractvalue { ptr, i32 } %11, 0
  %13 = extractvalue { ptr, i32 } %11, 1
  store ptr %12, ptr %1, align 8
  %14 = getelementptr inbounds nuw i8, ptr %1, i64 8
  store i32 %13, ptr %14, align 8
  invoke fastcc void @"_ZN4core3ptr107drop_in_place$LT$core..pin..Pin$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$$GT$17h16e63f02874e6d4bE"(ptr nonnull align 8 %pal) #18
          to label %bb3 unwind label %terminate

bb1:                                              ; preds = %"_ZN5alloc5boxed12Box$LT$T$GT$3new17hcf4e38c72ec61ff8E.exit"
  %_0 = load ptr, ptr %pal, align 8
  ret ptr %_0

terminate:                                        ; preds = %cleanup
  %15 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() #19
  unreachable

bb3:                                              ; preds = %cleanup
  %16 = load ptr, ptr %1, align 8
  %17 = load i32, ptr %14, align 8
  %18 = insertvalue { ptr, i32 } poison, ptr %16, 0
  %19 = insertvalue { ptr, i32 } %18, i32 %17, 1
  br label %common.resume
}

; Function Attrs: cold uwtable
define internal fastcc align 8 ptr @"_ZN3std3sys4sync8once_box16OnceBox$LT$T$GT$10initialize17h4385eabc33713dc5E"(ptr align 8 %self) unnamed_addr #2 {
start:
  %_x = alloca [8 x i8], align 8
  %_5 = alloca [16 x i8], align 8
  %_0 = alloca [8 x i8], align 8
  %pin = call fastcc align 8 ptr @"_ZN3std3sys4sync5mutex7pthread5Mutex3get28_$u7b$$u7b$closure$u7d$$u7d$17hee19cf72541d3ff4E"() #17
  %0 = call fastcc { i64, ptr } @_ZN4core4sync6atomic23atomic_compare_exchange17hf04900909c59f5c6E(ptr %self, ptr null, ptr %pin, i8 1, i8 2) #17
  %1 = extractvalue { i64, ptr } %0, 0
  %2 = extractvalue { i64, ptr } %0, 1
  store i64 %1, ptr %_5, align 8
  %_7 = load i64, ptr %_5, align 8
  %3 = trunc nuw i64 %_7 to i1
  br i1 %3, label %bb7, label %bb4

bb4:                                              ; preds = %start
  store ptr %pin, ptr %_0, align 8
  br label %bb5

bb5:                                              ; preds = %bb7, %bb4
  %4 = load ptr, ptr %_0, align 8
  ret ptr %4

bb7:                                              ; preds = %start
  call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h7a731b58e8a96e67E"(ptr %pin, ptr align 8 @alloc_f3e0677e290b352e2bbf29c71c865d8b) #20
  store ptr %pin, ptr %_x, align 8
  call fastcc void @"_ZN4core3ptr85drop_in_place$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$17h8aa56349be3acac6E"(ptr nonnull align 8 %_x)
  store ptr %2, ptr %_0, align 8
  br label %bb5
}

; Function Attrs: inlinehint uwtable
define internal fastcc align 8 ptr @"_ZN3std3sys4sync8once_box16OnceBox$LT$T$GT$11get_or_init17h06d1a803cedd6c88E"(ptr align 8 %self) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_8 = alloca [1 x i8], align 1
  %_0 = alloca [8 x i8], align 8
  store i8 1, ptr %_8, align 1
  %ptr = invoke fastcc ptr @_ZN4core4sync6atomic11atomic_load17hc3f2b9b4b30e110eE(ptr %self, i8 2)
          to label %bb6 unwind label %cleanup

cleanup:                                          ; preds = %bb7, %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds nuw i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  %5 = load ptr, ptr %0, align 8
  %6 = load i32, ptr %4, align 8
  %7 = insertvalue { ptr, i32 } poison, ptr %5, 0
  %8 = insertvalue { ptr, i32 } %7, i32 %6, 1
  resume { ptr, i32 } %8

bb6:                                              ; preds = %start
  %_14 = ptrtoint ptr %ptr to i64
  %_12 = icmp eq i64 %_14, 0
  br i1 %_12, label %bb7, label %bb8

bb8:                                              ; preds = %bb6
  store ptr %ptr, ptr %_0, align 8
  br label %bb2

bb7:                                              ; preds = %bb6
  store i8 0, ptr %_8, align 1
  %9 = invoke fastcc align 8 ptr @"_ZN3std3sys4sync8once_box16OnceBox$LT$T$GT$10initialize17h4385eabc33713dc5E"(ptr align 8 %self)
          to label %bb1 unwind label %cleanup

bb2:                                              ; preds = %bb1, %bb8
  %10 = load ptr, ptr %_0, align 8
  ret ptr %10

bb1:                                              ; preds = %bb7
  store ptr %9, ptr %_0, align 8
  br label %bb2
}

; Function Attrs: noinline uwtable
define internal fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h56ff68a8d5e61d4cE(ptr %f) unnamed_addr #3 {
start:
  call fastcc void @_ZN4core3ops8function6FnOnce9call_once17hcf48d410289b5057E(ptr %f) #17
  call void asm sideeffect "", "~{memory}"(), !srcloc !3
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @_ZN3std4sync6poison10map_result17h287d2481d68eaee1E(ptr sret([24 x i8]) align 8 %_0, i1 zeroext %0, i8 %1, ptr align 8 %f) unnamed_addr #0 {
start:
  %result = alloca [2 x i8], align 1
  %2 = zext i1 %0 to i8
  store i8 %2, ptr %result, align 1
  %3 = load i8, ptr %result, align 1
  %4 = trunc nuw i8 %3 to i1
  br i1 %4, label %bb2, label %bb3

bb2:                                              ; preds = %start
  %data = trunc nuw i8 %1 to i1
  %5 = call fastcc { ptr, i1 } @"_ZN3std4sync6poison5mutex19MutexGuard$LT$T$GT$3new28_$u7b$$u7b$closure$u7d$$u7d$17h0528407e7a8dfd8cE"(ptr align 8 %f, i1 zeroext %data) #17
  %data.0 = extractvalue { ptr, i1 } %5, 0
  %data.1 = extractvalue { ptr, i1 } %5, 1
  %6 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  store ptr %data.0, ptr %6, align 8
  %7 = getelementptr inbounds nuw i8, ptr %6, i64 8
  %8 = zext i1 %data.1 to i8
  store i8 %8, ptr %7, align 8
  store i64 1, ptr %_0, align 8
  br label %bb6

bb3:                                              ; preds = %start
  %t = trunc nuw i8 %1 to i1
  %9 = call fastcc { ptr, i1 } @"_ZN3std4sync6poison5mutex19MutexGuard$LT$T$GT$3new28_$u7b$$u7b$closure$u7d$$u7d$17h0528407e7a8dfd8cE"(ptr align 8 %f, i1 zeroext %t) #17
  %_5.0 = extractvalue { ptr, i1 } %9, 0
  %_5.1 = extractvalue { ptr, i1 } %9, 1
  %10 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  store ptr %_5.0, ptr %10, align 8
  %11 = getelementptr inbounds nuw i8, ptr %10, i64 8
  %12 = zext i1 %_5.1 to i8
  store i8 %12, ptr %11, align 8
  store i64 0, ptr %_0, align 8
  br label %bb6

bb6:                                              ; preds = %bb3, %bb2
  ret void
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @_ZN3std4sync6poison4Flag4done17h3e775d6f3bb567f7E(ptr align 1 %self, ptr align 1 %guard) unnamed_addr #1 {
start:
  %0 = load i8, ptr %guard, align 1
  %_3 = trunc nuw i8 %0 to i1
  br i1 %_3, label %bb3, label %bb1

bb1:                                              ; preds = %start
  %_9 = call fastcc i64 @_ZN4core4sync6atomic11atomic_load17h2104cd8f1bcd5976E(ptr @_ZN3std9panicking11panic_count18GLOBAL_PANIC_COUNT17h62e5a1aa30f496cbE, i8 0) #17
  %_8 = and i64 %_9, 9223372036854775807
  %_7 = icmp eq i64 %_8, 0
  br i1 %_7, label %bb3, label %bb5

bb3:                                              ; preds = %bb1, %bb2, %bb5, %start
  ret void

bb5:                                              ; preds = %bb1
  %_6 = call zeroext i1 @_ZN3std9panicking11panic_count17is_zero_slow_path17h45c11ed097613adbE() #16
  %_4 = xor i1 %_6, true
  br i1 %_4, label %bb2, label %bb3

bb2:                                              ; preds = %bb5
  call fastcc void @_ZN4core4sync6atomic12atomic_store17h522c64f4bcad0d23E(ptr %self, i8 1, i8 0) #17
  br label %bb3
}

; Function Attrs: inlinehint uwtable
define internal fastcc { i1, i8 } @_ZN3std4sync6poison4Flag5guard17hdb1ccc77aa244d54E(ptr align 1 %self) unnamed_addr #1 {
start:
  %_6 = alloca [1 x i8], align 1
  %_0 = alloca [2 x i8], align 1
  %_9 = call fastcc i64 @_ZN4core4sync6atomic11atomic_load17h2104cd8f1bcd5976E(ptr @_ZN3std9panicking11panic_count18GLOBAL_PANIC_COUNT17h62e5a1aa30f496cbE, i8 0) #17
  %_8 = and i64 %_9, 9223372036854775807
  %_7 = icmp eq i64 %_8, 0
  br i1 %_7, label %bb4, label %bb5

bb5:                                              ; preds = %start
  %0 = call zeroext i1 @_ZN3std9panicking11panic_count17is_zero_slow_path17h45c11ed097613adbE() #16
  %1 = zext i1 %0 to i8
  store i8 %1, ptr %_6, align 1
  br label %bb6

bb4:                                              ; preds = %start
  store i8 1, ptr %_6, align 1
  br label %bb6

bb6:                                              ; preds = %bb4, %bb5
  %2 = load i8, ptr %_6, align 1
  %3 = trunc nuw i8 %2 to i1
  %_3 = xor i1 %3, true
  %_15 = call fastcc i8 @_ZN4core4sync6atomic11atomic_load17h87cfb5b6ba8f4633E(ptr %self, i8 0) #17
  %_4 = icmp ne i8 %_15, 0
  br i1 %_4, label %bb1, label %bb2

bb2:                                              ; preds = %bb6
  %4 = getelementptr inbounds nuw i8, ptr %_0, i64 1
  %5 = zext i1 %_3 to i8
  store i8 %5, ptr %4, align 1
  store i8 0, ptr %_0, align 1
  br label %bb3

bb1:                                              ; preds = %bb6
  %6 = getelementptr inbounds nuw i8, ptr %_0, i64 1
  %7 = zext i1 %_3 to i8
  store i8 %7, ptr %6, align 1
  store i8 1, ptr %_0, align 1
  br label %bb3

bb3:                                              ; preds = %bb1, %bb2
  %8 = load i8, ptr %_0, align 1
  %9 = trunc nuw i8 %8 to i1
  %10 = getelementptr inbounds nuw i8, ptr %_0, i64 1
  %11 = load i8, ptr %10, align 1
  %12 = insertvalue { i1, i8 } poison, i1 %9, 0
  %13 = insertvalue { i1, i8 } %12, i8 %11, 1
  ret { i1, i8 } %13
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @"_ZN3std4sync6poison5mutex14Mutex$LT$T$GT$3new17hcbdf127432bcdbd3E"(ptr sret([16 x i8]) align 8 %_0, i32 %t) unnamed_addr #1 {
start:
  %_7 = alloca [1 x i8], align 1
  %_6 = alloca [8 x i8], align 8
  %_5 = alloca [8 x i8], align 8
  %_3 = alloca [1 x i8], align 1
  %_2 = alloca [8 x i8], align 8
  store ptr null, ptr %_6, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 8 %_5, ptr nonnull align 8 %_6, i64 8, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 8 %_2, ptr nonnull align 8 %_5, i64 8, i1 false)
  store i8 0, ptr %_7, align 1
  call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 1 %_3, ptr nonnull align 1 %_7, i64 1, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_0, ptr nonnull align 8 %_2, i64 8, i1 false)
  %0 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 8 %0, ptr nonnull align 1 %_3, i64 1, i1 false)
  %1 = getelementptr inbounds nuw i8, ptr %_0, i64 12
  store i32 %t, ptr %1, align 4
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN3std4sync6poison5mutex14Mutex$LT$T$GT$4lock17h03237c1ca5a75c8eE"(ptr sret([24 x i8]) align 8 %_0, ptr align 8 %self) unnamed_addr #0 {
start:
  %_4 = call fastcc align 8 ptr @"_ZN3std3sys4sync8once_box16OnceBox$LT$T$GT$11get_or_init17h06d1a803cedd6c88E"(ptr align 8 %self) #17
  call void @_ZN3std3sys3pal4unix4sync5mutex5Mutex4lock17h965e2ed233aabc24E(ptr align 8 %_4)
  %_7 = getelementptr inbounds nuw i8, ptr %self, i64 8
  %0 = call fastcc { i1, i8 } @_ZN3std4sync6poison4Flag5guard17hdb1ccc77aa244d54E(ptr nonnull align 1 %_7) #17
  %_6.0 = extractvalue { i1, i8 } %0, 0
  %_6.1 = extractvalue { i1, i8 } %0, 1
  call fastcc void @_ZN3std4sync6poison10map_result17h287d2481d68eaee1E(ptr sret([24 x i8]) align 8 %_0, i1 zeroext %_6.0, i8 %_6.1, ptr align 8 %self)
  ret void
}

; Function Attrs: inlinehint uwtable
define internal fastcc { ptr, i1 } @"_ZN3std4sync6poison5mutex19MutexGuard$LT$T$GT$3new28_$u7b$$u7b$closure$u7d$$u7d$17h0528407e7a8dfd8cE"(ptr align 8 %_1, i1 zeroext %guard) unnamed_addr #1 {
start:
  %0 = insertvalue { ptr, i1 } poison, ptr %_1, 0
  %1 = insertvalue { ptr, i1 } %0, i1 %guard, 1
  ret { ptr, i1 } %1
}

; Function Attrs: inlinehint uwtable
define internal range(i32 0, 256) i32 @"_ZN4core3ops8function6FnOnce40call_once$u7b$$u7b$vtable.shim$u7d$$u7d$17ha72aeeb91f230513E"(ptr %_1) unnamed_addr #1 {
start:
  %0 = load ptr, ptr %_1, align 8
  %_0 = call fastcc i32 @_ZN4core3ops8function6FnOnce9call_once17h460ffdf2a99412efE(ptr %0) #17
  ret i32 %_0
}

; Function Attrs: inlinehint uwtable
define internal fastcc range(i32 0, 256) i32 @_ZN4core3ops8function6FnOnce9call_once17h460ffdf2a99412efE(ptr %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %1 = alloca [16 x i8], align 8
  %_1 = alloca [8 x i8], align 8
  store ptr %0, ptr %_1, align 8
  %_0 = invoke i32 @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17he8346d18f6a9298cE"(ptr nonnull align 8 %_1)
          to label %bb1 unwind label %cleanup

cleanup:                                          ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %1, align 8
  %5 = load ptr, ptr %1, align 8
  %6 = insertvalue { ptr, i32 } poison, ptr %5, 0
  %7 = insertvalue { ptr, i32 } %6, i32 %4, 1
  resume { ptr, i32 } %7

bb1:                                              ; preds = %start
  ret i32 %_0
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @_ZN4core3ops8function6FnOnce9call_once17hcf48d410289b5057E(ptr %_1) unnamed_addr #1 {
start:
  call void %_1()
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr101drop_in_place$LT$std..sys..sync..once_box..OnceBox$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$17h1e11152c52f12e8cE"(ptr align 8 %_1) unnamed_addr #0 {
start:
  call fastcc void @"_ZN84_$LT$std..sys..sync..once_box..OnceBox$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h335537d06c491ae4E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: uwtable
define internal void @"_ZN4core3ptr106drop_in_place$LT$std..sync..poison..PoisonError$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$$GT$17h10f6d48ff3d8a13dE"(ptr align 8 %_1) unnamed_addr #0 {
start:
  call fastcc void @"_ZN4core3ptr68drop_in_place$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$17h83209fe2b260354aE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr107drop_in_place$LT$core..pin..Pin$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$$GT$17h16e63f02874e6d4bE"(ptr align 8 %_1) unnamed_addr #0 {
start:
  call fastcc void @"_ZN4core3ptr85drop_in_place$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$17h8aa56349be3acac6E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr135drop_in_place$LT$core..option..Option$LT$core..pin..Pin$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$$GT$$GT$17hf554b68f41592d1cE"(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = ptrtoint ptr %0 to i64
  %2 = icmp eq i64 %1, 0
  br i1 %2, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  call fastcc void @"_ZN4core3ptr107drop_in_place$LT$core..pin..Pin$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$$GT$17h16e63f02874e6d4bE"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr58drop_in_place$LT$std..sys..sync..mutex..pthread..Mutex$GT$17h8800a10b983451aeE"(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  invoke void @"_ZN79_$LT$std..sys..sync..mutex..pthread..Mutex$u20$as$u20$core..ops..drop..Drop$GT$4drop17hf92f835d1029afbfE"(ptr align 8 %_1)
          to label %bb4 unwind label %cleanup

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds nuw i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  invoke fastcc void @"_ZN4core3ptr101drop_in_place$LT$std..sys..sync..once_box..OnceBox$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$17h1e11152c52f12e8cE"(ptr align 8 %_1) #18
          to label %bb1 unwind label %terminate

bb4:                                              ; preds = %start
  call fastcc void @"_ZN4core3ptr101drop_in_place$LT$std..sys..sync..once_box..OnceBox$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$17h1e11152c52f12e8cE"(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %cleanup
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() #19
  unreachable

bb1:                                              ; preds = %cleanup
  %6 = load ptr, ptr %0, align 8
  %7 = load i32, ptr %4, align 8
  %8 = insertvalue { ptr, i32 } poison, ptr %6, 0
  %9 = insertvalue { ptr, i32 } %8, i32 %7, 1
  resume { ptr, i32 } %9
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$17he203202c998fc0a5E"(ptr align 8 %_1) unnamed_addr #0 {
start:
  call void @"_ZN81_$LT$std..sys..pal..unix..sync..mutex..Mutex$u20$as$u20$core..ops..drop..Drop$GT$4drop17h79078ad0b916caa2E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr63drop_in_place$LT$std..sync..poison..mutex..Mutex$LT$i32$GT$$GT$17heee0130ac1b2c559E"(ptr align 8 %_1) unnamed_addr #0 {
start:
  call fastcc void @"_ZN4core3ptr58drop_in_place$LT$std..sys..sync..mutex..pthread..Mutex$GT$17h8800a10b983451aeE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr68drop_in_place$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$17h83209fe2b260354aE"(ptr align 8 %_1) unnamed_addr #0 {
start:
  call fastcc void @"_ZN87_$LT$std..sync..poison..mutex..MutexGuard$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hfc188d80de36802bE"(ptr align 8 %_1) #17
  ret void
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN4core3ptr85drop_in_place$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$17h8aa56349be3acac6E"(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_6 = load ptr, ptr %_1, align 8
  invoke fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$17he203202c998fc0a5E"(ptr align 8 %_6)
          to label %bb3 unwind label %cleanup

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds nuw i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  invoke fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hd53cb8c799c90f14E"(ptr nonnull align 8 %_1) #18
          to label %bb1 unwind label %terminate

bb3:                                              ; preds = %start
  call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hd53cb8c799c90f14E"(ptr nonnull align 8 %_1) #17
  ret void

terminate:                                        ; preds = %cleanup
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() #19
  unreachable

bb1:                                              ; preds = %cleanup
  %6 = load ptr, ptr %0, align 8
  %7 = load i32, ptr %4, align 8
  %8 = insertvalue { ptr, i32 } poison, ptr %6, 0
  %9 = insertvalue { ptr, i32 } %8, i32 %7, 1
  resume { ptr, i32 } %9
}

; Function Attrs: inlinehint nounwind uwtable
define internal fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h7a731b58e8a96e67E"(ptr %ptr, ptr align 8 %0) unnamed_addr #4 {
start:
  %_6 = ptrtoint ptr %ptr to i64
  %_2 = icmp eq i64 %_6, 0
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
  ret void

bb1:                                              ; preds = %start
  call void @_ZN4core9panicking18panic_nounwind_fmt17hbf0afcf6d5b364a7E(ptr @alloc_560a59ed819b9d9a5841f6e731c4c8e5, ptr inttoptr (i64 421 to ptr), i1 zeroext false, ptr align 8 %0) #21
  unreachable
}

; Function Attrs: inlinehint uwtable
define internal fastcc i64 @_ZN4core4sync6atomic11atomic_load17h2104cd8f1bcd5976E(ptr %dst, i8 %order) unnamed_addr #1 {
start:
  %_0 = alloca [8 x i8], align 8
  %_3 = zext i8 %order to i64
  switch i64 %_3, label %bb1 [
    i64 0, label %bb6
    i64 1, label %bb3
    i64 2, label %bb5
    i64 3, label %bb2
    i64 4, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb6:                                              ; preds = %start
  %0 = load atomic i64, ptr %dst monotonic, align 8
  store i64 %0, ptr %_0, align 8
  br label %bb7

bb3:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_9cd20c3e415f4d39f0ceb012cb758628, ptr inttoptr (i64 81 to ptr), ptr align 8 @alloc_961d418aac11e76e9307faf11b17fd21) #22
  unreachable

bb5:                                              ; preds = %start
  %1 = load atomic i64, ptr %dst acquire, align 8
  store i64 %1, ptr %_0, align 8
  br label %bb7

bb2:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_96ab912d0054b46da785b206a96c9a45, ptr inttoptr (i64 99 to ptr), ptr align 8 @alloc_848439f66545cab3303228428017b23c) #22
  unreachable

bb4:                                              ; preds = %start
  %2 = load atomic i64, ptr %dst seq_cst, align 8
  store i64 %2, ptr %_0, align 8
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  %3 = load i64, ptr %_0, align 8
  ret i64 %3
}

; Function Attrs: inlinehint uwtable
define internal fastcc i8 @_ZN4core4sync6atomic11atomic_load17h87cfb5b6ba8f4633E(ptr %dst, i8 %order) unnamed_addr #1 {
start:
  %_0 = alloca [1 x i8], align 1
  %_3 = zext i8 %order to i64
  switch i64 %_3, label %bb1 [
    i64 0, label %bb6
    i64 1, label %bb3
    i64 2, label %bb5
    i64 3, label %bb2
    i64 4, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb6:                                              ; preds = %start
  %0 = load atomic i8, ptr %dst monotonic, align 1
  store i8 %0, ptr %_0, align 1
  br label %bb7

bb3:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_9cd20c3e415f4d39f0ceb012cb758628, ptr inttoptr (i64 81 to ptr), ptr align 8 @alloc_961d418aac11e76e9307faf11b17fd21) #22
  unreachable

bb5:                                              ; preds = %start
  %1 = load atomic i8, ptr %dst acquire, align 1
  store i8 %1, ptr %_0, align 1
  br label %bb7

bb2:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_96ab912d0054b46da785b206a96c9a45, ptr inttoptr (i64 99 to ptr), ptr align 8 @alloc_848439f66545cab3303228428017b23c) #22
  unreachable

bb4:                                              ; preds = %start
  %2 = load atomic i8, ptr %dst seq_cst, align 1
  store i8 %2, ptr %_0, align 1
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  %3 = load i8, ptr %_0, align 1
  ret i8 %3
}

; Function Attrs: inlinehint uwtable
define internal fastcc ptr @_ZN4core4sync6atomic11atomic_load17hc3f2b9b4b30e110eE(ptr %dst, i8 %order) unnamed_addr #1 {
start:
  %_0 = alloca [8 x i8], align 8
  %_3 = zext i8 %order to i64
  switch i64 %_3, label %bb1 [
    i64 0, label %bb6
    i64 1, label %bb3
    i64 2, label %bb5
    i64 3, label %bb2
    i64 4, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb6:                                              ; preds = %start
  %0 = load atomic ptr, ptr %dst monotonic, align 8
  store ptr %0, ptr %_0, align 8
  br label %bb7

bb3:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_9cd20c3e415f4d39f0ceb012cb758628, ptr inttoptr (i64 81 to ptr), ptr align 8 @alloc_961d418aac11e76e9307faf11b17fd21) #22
  unreachable

bb5:                                              ; preds = %start
  %1 = load atomic ptr, ptr %dst acquire, align 8
  store ptr %1, ptr %_0, align 8
  br label %bb7

bb2:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_96ab912d0054b46da785b206a96c9a45, ptr inttoptr (i64 99 to ptr), ptr align 8 @alloc_848439f66545cab3303228428017b23c) #22
  unreachable

bb4:                                              ; preds = %start
  %2 = load atomic ptr, ptr %dst seq_cst, align 8
  store ptr %2, ptr %_0, align 8
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  %3 = load ptr, ptr %_0, align 8
  ret ptr %3
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @_ZN4core4sync6atomic12atomic_store17h522c64f4bcad0d23E(ptr %dst, i8 %val, i8 %order) unnamed_addr #1 {
start:
  %_4 = zext i8 %order to i64
  switch i64 %_4, label %bb1 [
    i64 0, label %bb6
    i64 1, label %bb5
    i64 2, label %bb3
    i64 3, label %bb2
    i64 4, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb6:                                              ; preds = %start
  store atomic i8 %val, ptr %dst monotonic, align 1
  br label %bb7

bb5:                                              ; preds = %start
  store atomic i8 %val, ptr %dst release, align 1
  br label %bb7

bb3:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_bf39103a6db665396aab4632362d9353, ptr inttoptr (i64 85 to ptr), ptr align 8 @alloc_63e6fa47fa86635e6c569f70886339d1) #22
  unreachable

bb2:                                              ; preds = %start
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_00c0bce0fa6327f8ec8e69d6d765d508, ptr inttoptr (i64 101 to ptr), ptr align 8 @alloc_5db69d1c190c806d1f3be362cddf73a4) #22
  unreachable

bb4:                                              ; preds = %start
  store atomic i8 %val, ptr %dst seq_cst, align 1
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  ret void
}

; Function Attrs: inlinehint uwtable
define internal fastcc { i64, ptr } @_ZN4core4sync6atomic23atomic_compare_exchange17hf04900909c59f5c6E(ptr %dst, ptr %old, ptr %new, i8 %success, i8 %failure) unnamed_addr #1 {
start:
  %_8 = alloca [16 x i8], align 8
  %_0 = alloca [16 x i8], align 8
  %_14 = zext i8 %success to i64
  switch i64 %_14, label %bb7 [
    i64 0, label %bb2
    i64 1, label %bb4
    i64 2, label %bb3
    i64 3, label %bb5
    i64 4, label %bb6
  ]

bb7:                                              ; preds = %start
  unreachable

bb2:                                              ; preds = %start
  %_9 = zext i8 %failure to i64
  switch i64 %_9, label %bb1 [
    i64 0, label %bb24
    i64 2, label %bb23
    i64 4, label %bb22
  ]

bb4:                                              ; preds = %start
  %_11 = zext i8 %failure to i64
  switch i64 %_11, label %bb1 [
    i64 0, label %bb18
    i64 2, label %bb17
    i64 4, label %bb16
  ]

bb3:                                              ; preds = %start
  %_10 = zext i8 %failure to i64
  switch i64 %_10, label %bb1 [
    i64 0, label %bb21
    i64 2, label %bb20
    i64 4, label %bb19
  ]

bb5:                                              ; preds = %start
  %_12 = zext i8 %failure to i64
  switch i64 %_12, label %bb1 [
    i64 0, label %bb15
    i64 2, label %bb14
    i64 4, label %bb13
  ]

bb6:                                              ; preds = %start
  %_13 = zext i8 %failure to i64
  switch i64 %_13, label %bb1 [
    i64 0, label %bb12
    i64 2, label %bb11
    i64 4, label %bb10
  ]

bb1:                                              ; preds = %bb6, %bb5, %bb3, %bb4, %bb2
  %_15 = zext i8 %failure to i64
  %0 = icmp eq i64 %_15, 1
  br i1 %0, label %bb8, label %bb9

bb24:                                             ; preds = %bb2
  %1 = cmpxchg ptr %dst, ptr %old, ptr %new monotonic monotonic, align 8
  %2 = extractvalue { ptr, i1 } %1, 0
  %3 = extractvalue { ptr, i1 } %1, 1
  %4 = zext i1 %3 to i8
  store ptr %2, ptr %_8, align 8
  %5 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %4, ptr %5, align 8
  br label %bb25

bb23:                                             ; preds = %bb2
  %6 = cmpxchg ptr %dst, ptr %old, ptr %new monotonic acquire, align 8
  %7 = extractvalue { ptr, i1 } %6, 0
  %8 = extractvalue { ptr, i1 } %6, 1
  %9 = zext i1 %8 to i8
  store ptr %7, ptr %_8, align 8
  %10 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %9, ptr %10, align 8
  br label %bb25

bb22:                                             ; preds = %bb2
  %11 = cmpxchg ptr %dst, ptr %old, ptr %new monotonic seq_cst, align 8
  %12 = extractvalue { ptr, i1 } %11, 0
  %13 = extractvalue { ptr, i1 } %11, 1
  %14 = zext i1 %13 to i8
  store ptr %12, ptr %_8, align 8
  %15 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %14, ptr %15, align 8
  br label %bb25

bb25:                                             ; preds = %bb10, %bb11, %bb12, %bb13, %bb14, %bb15, %bb19, %bb20, %bb21, %bb16, %bb17, %bb18, %bb22, %bb23, %bb24
  %val = load ptr, ptr %_8, align 8
  %16 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  %17 = load i8, ptr %16, align 8
  %ok = trunc nuw i8 %17 to i1
  br i1 %ok, label %bb26, label %bb27

bb18:                                             ; preds = %bb4
  %18 = cmpxchg ptr %dst, ptr %old, ptr %new release monotonic, align 8
  %19 = extractvalue { ptr, i1 } %18, 0
  %20 = extractvalue { ptr, i1 } %18, 1
  %21 = zext i1 %20 to i8
  store ptr %19, ptr %_8, align 8
  %22 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %21, ptr %22, align 8
  br label %bb25

bb17:                                             ; preds = %bb4
  %23 = cmpxchg ptr %dst, ptr %old, ptr %new release acquire, align 8
  %24 = extractvalue { ptr, i1 } %23, 0
  %25 = extractvalue { ptr, i1 } %23, 1
  %26 = zext i1 %25 to i8
  store ptr %24, ptr %_8, align 8
  %27 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %26, ptr %27, align 8
  br label %bb25

bb16:                                             ; preds = %bb4
  %28 = cmpxchg ptr %dst, ptr %old, ptr %new release seq_cst, align 8
  %29 = extractvalue { ptr, i1 } %28, 0
  %30 = extractvalue { ptr, i1 } %28, 1
  %31 = zext i1 %30 to i8
  store ptr %29, ptr %_8, align 8
  %32 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %31, ptr %32, align 8
  br label %bb25

bb21:                                             ; preds = %bb3
  %33 = cmpxchg ptr %dst, ptr %old, ptr %new acquire monotonic, align 8
  %34 = extractvalue { ptr, i1 } %33, 0
  %35 = extractvalue { ptr, i1 } %33, 1
  %36 = zext i1 %35 to i8
  store ptr %34, ptr %_8, align 8
  %37 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %36, ptr %37, align 8
  br label %bb25

bb20:                                             ; preds = %bb3
  %38 = cmpxchg ptr %dst, ptr %old, ptr %new acquire acquire, align 8
  %39 = extractvalue { ptr, i1 } %38, 0
  %40 = extractvalue { ptr, i1 } %38, 1
  %41 = zext i1 %40 to i8
  store ptr %39, ptr %_8, align 8
  %42 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %41, ptr %42, align 8
  br label %bb25

bb19:                                             ; preds = %bb3
  %43 = cmpxchg ptr %dst, ptr %old, ptr %new acquire seq_cst, align 8
  %44 = extractvalue { ptr, i1 } %43, 0
  %45 = extractvalue { ptr, i1 } %43, 1
  %46 = zext i1 %45 to i8
  store ptr %44, ptr %_8, align 8
  %47 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %46, ptr %47, align 8
  br label %bb25

bb15:                                             ; preds = %bb5
  %48 = cmpxchg ptr %dst, ptr %old, ptr %new acq_rel monotonic, align 8
  %49 = extractvalue { ptr, i1 } %48, 0
  %50 = extractvalue { ptr, i1 } %48, 1
  %51 = zext i1 %50 to i8
  store ptr %49, ptr %_8, align 8
  %52 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %51, ptr %52, align 8
  br label %bb25

bb14:                                             ; preds = %bb5
  %53 = cmpxchg ptr %dst, ptr %old, ptr %new acq_rel acquire, align 8
  %54 = extractvalue { ptr, i1 } %53, 0
  %55 = extractvalue { ptr, i1 } %53, 1
  %56 = zext i1 %55 to i8
  store ptr %54, ptr %_8, align 8
  %57 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %56, ptr %57, align 8
  br label %bb25

bb13:                                             ; preds = %bb5
  %58 = cmpxchg ptr %dst, ptr %old, ptr %new acq_rel seq_cst, align 8
  %59 = extractvalue { ptr, i1 } %58, 0
  %60 = extractvalue { ptr, i1 } %58, 1
  %61 = zext i1 %60 to i8
  store ptr %59, ptr %_8, align 8
  %62 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %61, ptr %62, align 8
  br label %bb25

bb12:                                             ; preds = %bb6
  %63 = cmpxchg ptr %dst, ptr %old, ptr %new seq_cst monotonic, align 8
  %64 = extractvalue { ptr, i1 } %63, 0
  %65 = extractvalue { ptr, i1 } %63, 1
  %66 = zext i1 %65 to i8
  store ptr %64, ptr %_8, align 8
  %67 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %66, ptr %67, align 8
  br label %bb25

bb11:                                             ; preds = %bb6
  %68 = cmpxchg ptr %dst, ptr %old, ptr %new seq_cst acquire, align 8
  %69 = extractvalue { ptr, i1 } %68, 0
  %70 = extractvalue { ptr, i1 } %68, 1
  %71 = zext i1 %70 to i8
  store ptr %69, ptr %_8, align 8
  %72 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %71, ptr %72, align 8
  br label %bb25

bb10:                                             ; preds = %bb6
  %73 = cmpxchg ptr %dst, ptr %old, ptr %new seq_cst seq_cst, align 8
  %74 = extractvalue { ptr, i1 } %73, 0
  %75 = extractvalue { ptr, i1 } %73, 1
  %76 = zext i1 %75 to i8
  store ptr %74, ptr %_8, align 8
  %77 = getelementptr inbounds nuw i8, ptr %_8, i64 8
  store i8 %76, ptr %77, align 8
  br label %bb25

bb27:                                             ; preds = %bb25
  %78 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  store ptr %val, ptr %78, align 8
  store i64 1, ptr %_0, align 8
  br label %bb28

bb26:                                             ; preds = %bb25
  %79 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  store ptr %val, ptr %79, align 8
  store i64 0, ptr %_0, align 8
  br label %bb28

bb28:                                             ; preds = %bb26, %bb27
  %80 = load i64, ptr %_0, align 8
  %81 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  %82 = load ptr, ptr %81, align 8
  %83 = insertvalue { i64, ptr } poison, i64 %80, 0
  %84 = insertvalue { i64, ptr } %83, ptr %82, 1
  ret { i64, ptr } %84

bb8:                                              ; preds = %bb1
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_5a43f8d94dd4505c1dba43832ce73af8, ptr inttoptr (i64 105 to ptr), ptr align 8 @alloc_8d2b0abefdf7931aa4c0ed4b0e1d7f99) #22
  unreachable

bb9:                                              ; preds = %bb1
  call void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr @alloc_7adef5546d83b439c7829602020737c6, ptr inttoptr (i64 123 to ptr), ptr align 8 @alloc_33ad646fd40017a51d91e987c4b89149) #22
  unreachable
}

; Function Attrs: inlinehint nounwind uwtable
define internal fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17h89846646582edfd6E(i64 %size, i64 %align, ptr align 8 %0) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
  %_3 = invoke zeroext i1 @_ZN4core5alloc6layout6Layout19is_size_align_valid17h536214074413be3eE(i64 %size, i64 %align)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking19panic_cannot_unwind17h3992364626a126abE() #19
  unreachable

bb1:                                              ; preds = %start
  br i1 %_3, label %bb2, label %bb3

bb3:                                              ; preds = %bb1
  call void @_ZN4core9panicking18panic_nounwind_fmt17hbf0afcf6d5b364a7E(ptr @alloc_1be5ea12ba708d9a11b6e93a7d387a75, ptr inttoptr (i64 563 to ptr), i1 zeroext false, ptr align 8 %0) #21
  unreachable

bb2:                                              ; preds = %bb1
  ret void
}

; Function Attrs: inlinehint uwtable
define internal fastcc i8 @"_ZN54_$LT$$LP$$RP$$u20$as$u20$std..process..Termination$GT$6report17hc1db8daec5c32c4eE"() unnamed_addr #1 {
start:
  ret i8 0
}

; Function Attrs: inlinehint uwtable
define internal fastcc ptr @_ZN5alloc5alloc15exchange_malloc17ha0de703d1755c029E(i64 %size, i64 %align) unnamed_addr #1 {
start:
  %_4 = alloca [16 x i8], align 8
  call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17h89846646582edfd6E(i64 %size, i64 %align, ptr align 8 @alloc_3bbdea8d157d20efad4ca5c7a5233d29) #20
  %0 = call fastcc { ptr, i64 } @_ZN5alloc5alloc6Global10alloc_impl17heea3f9e3754c6ddcE(ptr align 1 inttoptr (i64 1 to ptr), i64 %align, i64 %size, i1 zeroext false) #17
  %1 = extractvalue { ptr, i64 } %0, 0
  store ptr %1, ptr %_4, align 8
  %2 = load ptr, ptr %_4, align 8
  %3 = ptrtoint ptr %2 to i64
  %4 = icmp eq i64 %3, 0
  %_5 = select i1 %4, i64 1, i64 0
  %5 = trunc nuw i64 %_5 to i1
  br i1 %5, label %bb2, label %bb3

bb2:                                              ; preds = %start
  call void @_ZN5alloc5alloc18handle_alloc_error17h77990a064974ed31E(i64 %align, i64 %size) #23
  unreachable

bb3:                                              ; preds = %start
  ret ptr %2
}

; Function Attrs: inlinehint uwtable
define internal fastcc { ptr, i64 } @_ZN5alloc5alloc6Global10alloc_impl17heea3f9e3754c6ddcE(ptr align 1 %self, i64 %layout.0, i64 %layout.1, i1 zeroext %zeroed) unnamed_addr #1 {
start:
  %raw_ptr = alloca [8 x i8], align 8
  %_0 = alloca [16 x i8], align 8
  %0 = icmp eq i64 %layout.1, 0
  br i1 %0, label %bb2, label %bb1

bb2:                                              ; preds = %start
  %data = inttoptr i64 %layout.0 to ptr
  call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h7a731b58e8a96e67E"(ptr %data, ptr align 8 @alloc_83e24cd34ddc112099fb30d06ec7ddc6) #20
  store ptr %data, ptr %_0, align 8
  %1 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  store i64 0, ptr %1, align 8
  br label %bb6

bb1:                                              ; preds = %start
  br i1 %zeroed, label %bb3, label %bb4

bb6:                                              ; preds = %bb16, %bb14, %bb2
  %2 = load ptr, ptr %_0, align 8
  %3 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  %4 = load i64, ptr %3, align 8
  %5 = insertvalue { ptr, i64 } poison, ptr %2, 0
  %6 = insertvalue { ptr, i64 } %5, i64 %4, 1
  ret { ptr, i64 } %6

bb4:                                              ; preds = %bb1
  call void @_RNvCshXwFllX56pT_7___rustc35___rust_no_alloc_shim_is_unstable_v2() #24
  %7 = call ptr @_RNvCshXwFllX56pT_7___rustc12___rust_alloc(i64 %layout.1, i64 %layout.0) #24
  store ptr %7, ptr %raw_ptr, align 8
  br label %bb5

bb3:                                              ; preds = %bb1
  call void @_RNvCshXwFllX56pT_7___rustc35___rust_no_alloc_shim_is_unstable_v2() #24
  %8 = call ptr @_RNvCshXwFllX56pT_7___rustc19___rust_alloc_zeroed(i64 %layout.1, i64 %layout.0) #24
  store ptr %8, ptr %raw_ptr, align 8
  br label %bb5

bb5:                                              ; preds = %bb3, %bb4
  %_36 = load ptr, ptr %raw_ptr, align 8
  %_37 = ptrtoint ptr %_36 to i64
  %_34 = icmp eq i64 %_37, 0
  br i1 %_34, label %bb14, label %bb16

bb14:                                             ; preds = %bb5
  store ptr null, ptr %_0, align 8
  br label %bb6

bb16:                                             ; preds = %bb5
  call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h7a731b58e8a96e67E"(ptr %_36, ptr align 8 @alloc_0d888cb02b73915492fe13f33187a5e6) #20
  call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h7a731b58e8a96e67E"(ptr %_36, ptr align 8 @alloc_83e24cd34ddc112099fb30d06ec7ddc6) #20
  store ptr %_36, ptr %_0, align 8
  %9 = getelementptr inbounds nuw i8, ptr %_0, i64 8
  store i64 %layout.1, ptr %9, align 8
  br label %bb6
}

; Function Attrs: uwtable
define hidden void @_ZN5mutex4main17hd6084da5933a64e7E() unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %e.i = alloca [16 x i8], align 8
  %1 = alloca [16 x i8], align 8
  %_3 = alloca [24 x i8], align 8
  %guard = alloca [16 x i8], align 8
  %m = alloca [16 x i8], align 8
  call fastcc void @"_ZN3std4sync6poison5mutex14Mutex$LT$T$GT$3new17hcbdf127432bcdbd3E"(ptr nonnull sret([16 x i8]) align 8 %m, i32 1234) #17
  invoke fastcc void @"_ZN3std4sync6poison5mutex14Mutex$LT$T$GT$4lock17h03237c1ca5a75c8eE"(ptr nonnull sret([24 x i8]) align 8 %_3, ptr nonnull align 8 %m)
          to label %bb2 unwind label %cleanup

bb8:                                              ; preds = %cleanup1, %cleanup.body
  invoke fastcc void @"_ZN4core3ptr63drop_in_place$LT$std..sync..poison..mutex..Mutex$LT$i32$GT$$GT$17heee0130ac1b2c559E"(ptr nonnull align 8 %m) #18
          to label %bb9 unwind label %terminate

cleanup:                                          ; preds = %bb4, %start
  %2 = landingpad { ptr, i32 }
          cleanup
  br label %cleanup.body

cleanup.body:                                     ; preds = %bb5.i, %cleanup
  %eh.lpad-body = phi { ptr, i32 } [ %2, %cleanup ], [ %22, %bb5.i ]
  %3 = extractvalue { ptr, i32 } %eh.lpad-body, 0
  %4 = extractvalue { ptr, i32 } %eh.lpad-body, 1
  store ptr %3, ptr %1, align 8
  %5 = getelementptr inbounds nuw i8, ptr %1, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb8

bb2:                                              ; preds = %start
  %_2.i = load i64, ptr %_3, align 8
  %6 = trunc nuw i64 %_2.i to i1
  br i1 %6, label %bb2.i, label %"_ZN4core6result19Result$LT$T$C$E$GT$6unwrap17h32edc27de38e075aE.exit"

bb2.i:                                            ; preds = %bb2
  %7 = getelementptr inbounds nuw i8, ptr %_3, i64 8
  %8 = load ptr, ptr %7, align 8
  %9 = getelementptr inbounds nuw i8, ptr %7, i64 8
  %10 = load i8, ptr %9, align 8
  %11 = trunc nuw i8 %10 to i1
  store ptr %8, ptr %e.i, align 8
  %12 = getelementptr inbounds nuw i8, ptr %e.i, i64 8
  %13 = zext i1 %11 to i8
  store i8 %13, ptr %12, align 8
  invoke void @_ZN4core6result13unwrap_failed17h1f9c817951eee5c5E(ptr align 1 @alloc_00ae4b301f7fab8ac9617c03fcbd7274, i64 43, ptr nonnull align 1 %e.i, ptr align 8 @vtable.1, ptr align 8 @alloc_4bba274272760ff6daafc739fb9adee0) #23
          to label %unreachable.i unwind label %cleanup.i

cleanup.i:                                        ; preds = %bb2.i
  %14 = landingpad { ptr, i32 }
          cleanup
  %15 = extractvalue { ptr, i32 } %14, 0
  %16 = extractvalue { ptr, i32 } %14, 1
  store ptr %15, ptr %0, align 8
  %17 = getelementptr inbounds nuw i8, ptr %0, i64 8
  store i32 %16, ptr %17, align 8
  invoke void @"_ZN4core3ptr106drop_in_place$LT$std..sync..poison..PoisonError$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$$GT$17h10f6d48ff3d8a13dE"(ptr nonnull align 8 %e.i) #18
          to label %bb5.i unwind label %terminate.i

unreachable.i:                                    ; preds = %bb2.i
  unreachable

terminate.i:                                      ; preds = %cleanup.i
  %18 = landingpad { ptr, i32 }
          cleanup
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() #19
  unreachable

bb5.i:                                            ; preds = %cleanup.i
  %19 = load ptr, ptr %0, align 8
  %20 = load i32, ptr %17, align 8
  %21 = insertvalue { ptr, i32 } poison, ptr %19, 0
  %22 = insertvalue { ptr, i32 } %21, i32 %20, 1
  br label %cleanup.body

"_ZN4core6result19Result$LT$T$C$E$GT$6unwrap17h32edc27de38e075aE.exit": ; preds = %bb2
  %23 = getelementptr inbounds nuw i8, ptr %_3, i64 8
  %t.0.i = load ptr, ptr %23, align 8
  %24 = getelementptr inbounds nuw i8, ptr %23, i64 8
  %25 = load i8, ptr %24, align 8
  %t.1.i = trunc nuw i8 %25 to i1
  store ptr %t.0.i, ptr %guard, align 8
  %26 = getelementptr inbounds nuw i8, ptr %guard, i64 8
  %27 = zext i1 %t.1.i to i8
  store i8 %27, ptr %26, align 8
  %_5 = invoke fastcc align 4 ptr @"_ZN92_$LT$std..sync..poison..mutex..MutexGuard$LT$T$GT$$u20$as$u20$core..ops..deref..DerefMut$GT$9deref_mut17he5e5a6a61112dc86E"(ptr nonnull align 8 %guard)
          to label %bb4 unwind label %cleanup1

cleanup1:                                         ; preds = %"_ZN4core6result19Result$LT$T$C$E$GT$6unwrap17h32edc27de38e075aE.exit"
  %28 = landingpad { ptr, i32 }
          cleanup
  %29 = extractvalue { ptr, i32 } %28, 0
  %30 = extractvalue { ptr, i32 } %28, 1
  store ptr %29, ptr %1, align 8
  %31 = getelementptr inbounds nuw i8, ptr %1, i64 8
  store i32 %30, ptr %31, align 8
  invoke fastcc void @"_ZN4core3ptr68drop_in_place$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$17h83209fe2b260354aE"(ptr nonnull align 8 %guard) #18
          to label %bb8 unwind label %terminate

bb4:                                              ; preds = %"_ZN4core6result19Result$LT$T$C$E$GT$6unwrap17h32edc27de38e075aE.exit"
  store i32 4321, ptr %_5, align 4
  invoke fastcc void @"_ZN4core3ptr68drop_in_place$LT$std..sync..poison..mutex..MutexGuard$LT$i32$GT$$GT$17h83209fe2b260354aE"(ptr nonnull align 8 %guard)
          to label %bb5 unwind label %cleanup

bb5:                                              ; preds = %bb4
  call fastcc void @"_ZN4core3ptr63drop_in_place$LT$std..sync..poison..mutex..Mutex$LT$i32$GT$$GT$17heee0130ac1b2c559E"(ptr nonnull align 8 %m)
  ret void

terminate:                                        ; preds = %cleanup1, %bb8
  %32 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() #19
  unreachable

bb9:                                              ; preds = %bb8
  %33 = load ptr, ptr %1, align 8
  %34 = getelementptr inbounds nuw i8, ptr %1, i64 8
  %35 = load i32, ptr %34, align 8
  %36 = insertvalue { ptr, i32 } poison, ptr %33, 0
  %37 = insertvalue { ptr, i32 } %36, i32 %35, 1
  resume { ptr, i32 } %37
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17h002e21c51a5397e5E"(ptr align 1 %self, ptr %ptr, i64 %layout.0, i64 %layout.1) unnamed_addr #1 {
start:
  %_4 = icmp ne i64 %layout.1, 0
  br i1 %_4, label %bb1, label %bb2

bb2:                                              ; preds = %bb1, %start
  ret void

bb1:                                              ; preds = %start
  call void @_RNvCshXwFllX56pT_7___rustc14___rust_dealloc(ptr %ptr, i64 %layout.1, i64 %layout.0) #24
  br label %bb2
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hd53cb8c799c90f14E"(ptr align 8 %self) unnamed_addr #1 {
start:
  %ptr = load ptr, ptr %self, align 8
  call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17h89846646582edfd6E(i64 64, i64 8, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #20
  %_8 = getelementptr inbounds nuw i8, ptr %self, i64 8
  call fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17h002e21c51a5397e5E"(ptr nonnull align 1 %_8, ptr %ptr, i64 8, i64 64) #17
  ret void
}

; Function Attrs: uwtable
define internal zeroext i1 @"_ZN76_$LT$std..sync..poison..PoisonError$LT$T$GT$$u20$as$u20$core..fmt..Debug$GT$3fmt17h53faa4b584b86e72E"(ptr align 8 %self, ptr align 8 %f) unnamed_addr #0 {
start:
  %_4 = alloca [16 x i8], align 8
  call void @_ZN4core3fmt9Formatter12debug_struct17h9026b03fc9492b76E(ptr nonnull sret([16 x i8]) align 8 %_4, ptr align 8 %f, ptr align 1 @alloc_8e2410b80645266732854088d21653bc, i64 11)
  %_0 = call zeroext i1 @_ZN4core3fmt8builders11DebugStruct21finish_non_exhaustive17h778f1eb7ce741ee6E(ptr nonnull align 8 %_4)
  ret i1 %_0
}

; Function Attrs: uwtable
define internal fastcc void @"_ZN84_$LT$std..sys..sync..once_box..OnceBox$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h335537d06c491ae4E"(ptr align 8 %self) unnamed_addr #0 {
start:
  %_2 = alloca [8 x i8], align 8
  %ptr = load ptr, ptr %self, align 8
  store ptr null, ptr %self, align 8
  %_9 = ptrtoint ptr %ptr to i64
  %_6 = icmp eq i64 %_9, 0
  br i1 %_6, label %bb2, label %bb5

bb2:                                              ; preds = %start
  store ptr null, ptr %_2, align 8
  br label %bb4

bb5:                                              ; preds = %start
  call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h7a731b58e8a96e67E"(ptr %ptr, ptr align 8 @alloc_f3e0677e290b352e2bbf29c71c865d8b) #20
  store ptr %ptr, ptr %_2, align 8
  br label %bb4

bb4:                                              ; preds = %bb5, %bb2
  call fastcc void @"_ZN4core3ptr135drop_in_place$LT$core..option..Option$LT$core..pin..Pin$LT$alloc..boxed..Box$LT$std..sys..pal..unix..sync..mutex..Mutex$GT$$GT$$GT$$GT$17hf554b68f41592d1cE"(ptr nonnull align 8 %_2)
  ret void
}

; Function Attrs: inlinehint uwtable
define internal fastcc void @"_ZN87_$LT$std..sync..poison..mutex..MutexGuard$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hfc188d80de36802bE"(ptr align 8 %self) unnamed_addr #1 {
start:
  %_7 = load ptr, ptr %self, align 8
  %_3 = getelementptr inbounds nuw i8, ptr %_7, i64 8
  %_4 = getelementptr inbounds nuw i8, ptr %self, i64 8
  call fastcc void @_ZN3std4sync6poison4Flag4done17h3e775d6f3bb567f7E(ptr nonnull align 1 %_3, ptr nonnull align 1 %_4) #17
  %_8 = load ptr, ptr %self, align 8
  %pointer = call fastcc ptr @_ZN4core4sync6atomic11atomic_load17hc3f2b9b4b30e110eE(ptr %_8, i8 0) #17
  call void @_ZN3std3sys3pal4unix4sync5mutex5Mutex6unlock17hddae98dc8a21c3faE(ptr align 8 %pointer)
  ret void
}

; Function Attrs: uwtable
define internal fastcc align 4 ptr @"_ZN92_$LT$std..sync..poison..mutex..MutexGuard$LT$T$GT$$u20$as$u20$core..ops..deref..DerefMut$GT$9deref_mut17he5e5a6a61112dc86E"(ptr align 8 %self) unnamed_addr #0 {
start:
  %_3 = load ptr, ptr %self, align 8
  %_4 = getelementptr inbounds nuw i8, ptr %_3, i64 12
  ret ptr %_4
}

; Function Attrs: uwtable
declare i64 @_ZN3std2rt19lang_start_internal17h0662b076b027b010E(ptr align 1, ptr align 8, i64, ptr, i8) unnamed_addr #0

; Function Attrs: nounwind uwtable
declare i32 @rust_eh_personality(i32, i32, i64, ptr, ptr) unnamed_addr #5

; Function Attrs: nocallback nofree nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #6

; Function Attrs: uwtable
declare void @_ZN3std3sys3pal4unix4sync5mutex5Mutex4init17ha789dcd9cd89f57cE(ptr align 8) unnamed_addr #0

; Function Attrs: cold minsize noinline noreturn nounwind optsize uwtable
declare void @_ZN4core9panicking16panic_in_cleanup17h7835a2d0cfa083fcE() unnamed_addr #7

; Function Attrs: cold noinline uwtable
declare zeroext i1 @_ZN3std9panicking11panic_count17is_zero_slow_path17h45c11ed097613adbE() unnamed_addr #8

; Function Attrs: uwtable
declare void @_ZN3std3sys3pal4unix4sync5mutex5Mutex4lock17h965e2ed233aabc24E(ptr align 8) unnamed_addr #0

; Function Attrs: uwtable
declare void @"_ZN79_$LT$std..sys..sync..mutex..pthread..Mutex$u20$as$u20$core..ops..drop..Drop$GT$4drop17hf92f835d1029afbfE"(ptr align 8) unnamed_addr #0

; Function Attrs: uwtable
declare void @"_ZN81_$LT$std..sys..pal..unix..sync..mutex..Mutex$u20$as$u20$core..ops..drop..Drop$GT$4drop17h79078ad0b916caa2E"(ptr align 8) unnamed_addr #0

; Function Attrs: cold noinline noreturn nounwind uwtable
declare void @_ZN4core9panicking18panic_nounwind_fmt17hbf0afcf6d5b364a7E(ptr, ptr, i1 zeroext, ptr align 8) unnamed_addr #9

; Function Attrs: cold noinline noreturn uwtable
declare void @_ZN4core9panicking9panic_fmt17h6f8816b337451651E(ptr, ptr, ptr align 8) unnamed_addr #10

; Function Attrs: uwtable
declare zeroext i1 @_ZN4core5alloc6layout6Layout19is_size_align_valid17h536214074413be3eE(i64, i64) unnamed_addr #0

; Function Attrs: cold minsize noinline noreturn nounwind optsize uwtable
declare void @_ZN4core9panicking19panic_cannot_unwind17h3992364626a126abE() unnamed_addr #7

; Function Attrs: cold noinline noreturn uwtable
declare void @_ZN4core6result13unwrap_failed17h1f9c817951eee5c5E(ptr align 1, i64, ptr align 1, ptr align 8, ptr align 8) unnamed_addr #10

; Function Attrs: cold minsize noreturn optsize uwtable
declare void @_ZN5alloc5alloc18handle_alloc_error17h77990a064974ed31E(i64, i64) unnamed_addr #11

; Function Attrs: nounwind uwtable
declare void @_RNvCshXwFllX56pT_7___rustc35___rust_no_alloc_shim_is_unstable_v2() unnamed_addr #5

; Function Attrs: nounwind allockind("alloc,uninitialized,aligned") allocsize(0) uwtable
declare noalias ptr @_RNvCshXwFllX56pT_7___rustc12___rust_alloc(i64, i64 allocalign) unnamed_addr #12

; Function Attrs: nounwind allockind("alloc,zeroed,aligned") allocsize(0) uwtable
declare noalias ptr @_RNvCshXwFllX56pT_7___rustc19___rust_alloc_zeroed(i64, i64 allocalign) unnamed_addr #13

; Function Attrs: nounwind allockind("free") uwtable
declare void @_RNvCshXwFllX56pT_7___rustc14___rust_dealloc(ptr allocptr, i64, i64) unnamed_addr #14

; Function Attrs: uwtable
declare void @_ZN4core3fmt9Formatter12debug_struct17h9026b03fc9492b76E(ptr sret([16 x i8]) align 8, ptr align 8, ptr align 1, i64) unnamed_addr #0

; Function Attrs: uwtable
declare zeroext i1 @_ZN4core3fmt8builders11DebugStruct21finish_non_exhaustive17h778f1eb7ce741ee6E(ptr align 8) unnamed_addr #0

; Function Attrs: uwtable
declare void @_ZN3std3sys3pal4unix4sync5mutex5Mutex6unlock17hddae98dc8a21c3faE(ptr align 8) unnamed_addr #0

define i32 @main(i32 %0, ptr %1) unnamed_addr #15 {
top:
  %2 = sext i32 %0 to i64
  %3 = call i64 @_ZN3std2rt10lang_start17ha83197ee3c1f1883E(ptr @_ZN5mutex4main17hd6084da5933a64e7E, i64 %2, ptr %1, i8 0)
  %4 = trunc i64 %3 to i32
  ret i32 %4
}

attributes #0 = { uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #1 = { inlinehint uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #2 = { cold uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #3 = { noinline uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #4 = { inlinehint nounwind uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #5 = { nounwind uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #6 = { nocallback nofree nounwind willreturn memory(argmem: readwrite) }
attributes #7 = { cold minsize noinline noreturn nounwind optsize uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #8 = { cold noinline uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #9 = { cold noinline noreturn nounwind uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #10 = { cold noinline noreturn uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #11 = { cold minsize noreturn optsize uwtable "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #12 = { nounwind allockind("alloc,uninitialized,aligned") allocsize(0) uwtable "alloc-family"="__rust_alloc" "alloc-variant-zeroed"="_RNvCshXwFllX56pT_7___rustc19___rust_alloc_zeroed" "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #13 = { nounwind allockind("alloc,zeroed,aligned") allocsize(0) uwtable "alloc-family"="__rust_alloc" "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #14 = { nounwind allockind("free") uwtable "alloc-family"="__rust_alloc" "frame-pointer"="non-leaf" "probe-stack"="inline-asm" "target-cpu"="apple-m1" }
attributes #15 = { "frame-pointer"="non-leaf" "target-cpu"="apple-m1" }
attributes #16 = { noinline }
attributes #17 = { inlinehint }
attributes #18 = { cold }
attributes #19 = { cold noreturn nounwind }
attributes #20 = { inlinehint nounwind }
attributes #21 = { noinline noreturn nounwind }
attributes #22 = { noinline noreturn }
attributes #23 = { noreturn }
attributes #24 = { nounwind }

!llvm.module.flags = !{!0, !1}
!llvm.ident = !{!2}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{!"rustc version 1.93.0 (254b59607 2026-01-19)"}
!3 = !{i64 15512236465789993}
