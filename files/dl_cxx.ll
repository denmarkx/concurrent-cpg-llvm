; ModuleID = 'dl_cxx.ll'
source_filename = "dl_cxx.cxx"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx15.2.0"

%"class.std::__1::mutex" = type { %struct._opaque_pthread_mutex_t }
%struct._opaque_pthread_mutex_t = type { i64, [56 x i8] }
%"class.std::__1::thread" = type { ptr }
%class.anon = type { i8 }
%class.anon.0 = type { i8 }
%"class.std::__1::unique_ptr" = type { %struct.anon }
%struct.anon = type { ptr }
%"class.std::__1::unique_ptr.2" = type { %struct.anon.3 }
%struct.anon.3 = type { ptr }
%"class.std::__1::tuple" = type { %"struct.std::__1::__tuple_impl" }
%"struct.std::__1::__tuple_impl" = type { %"class.std::__1::__tuple_leaf" }
%"class.std::__1::__tuple_leaf" = type { %"class.std::__1::unique_ptr" }
%"class.std::__1::__thread_specific_ptr" = type { i64 }
%"class.std::__1::lock_guard" = type { ptr }
%"class.std::__1::unique_ptr.11" = type { %struct.anon.12 }
%struct.anon.12 = type { ptr }
%"class.std::__1::tuple.13" = type { %"struct.std::__1::__tuple_impl.14" }
%"struct.std::__1::__tuple_impl.14" = type { %"class.std::__1::__tuple_leaf" }

@a = global %"class.std::__1::mutex" { %struct._opaque_pthread_mutex_t { i64 850045863, [56 x i8] zeroinitializer } }, align 8
@__dso_handle = external hidden global i8
@b = global %"class.std::__1::mutex" { %struct._opaque_pthread_mutex_t { i64 850045863, [56 x i8] zeroinitializer } }, align 8
@x = global i32 0, align 4
@.str = private unnamed_addr constant [26 x i8] c"thread constructor failed\00", align 1
@llvm.global_ctors = appending global [1 x { i32, ptr, ptr }] [{ i32, ptr, ptr } { i32 65535, ptr @_GLOBAL__sub_I_dl_cxx.cxx, ptr null }]

; Function Attrs: noinline ssp uwtable(sync)
define internal void @__cxx_global_var_init() #0 section "__TEXT,__StaticInit,regular,pure_instructions" {
  %1 = call i32 @__cxa_atexit(ptr @_ZNSt3__15mutexD1Ev, ptr @a, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: nounwind
declare noundef ptr @_ZNSt3__15mutexD1Ev(ptr noundef nonnull returned align 8 dereferenceable(64)) unnamed_addr #1

; Function Attrs: nounwind
declare i32 @__cxa_atexit(ptr, ptr, ptr) #2

; Function Attrs: noinline ssp uwtable(sync)
define internal void @__cxx_global_var_init.1() #0 section "__TEXT,__StaticInit,regular,pure_instructions" {
  %1 = call i32 @__cxa_atexit(ptr @_ZNSt3__15mutexD1Ev, ptr @b, ptr @__dso_handle) #2
  ret void
}

; Function Attrs: mustprogress noinline norecurse ssp uwtable(sync)
define noundef i32 @main() #3 personality ptr @__gxx_personality_v0 {
  %1 = alloca %"class.std::__1::thread", align 8
  %2 = alloca %class.anon, align 1
  %3 = alloca %"class.std::__1::thread", align 8
  %4 = alloca %class.anon.0, align 1
  %5 = call noundef ptr @"_ZNSt3__16threadC1B8ne210108IZ4mainE3$_0JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2)
  %6 = invoke noundef ptr @"_ZNSt3__16threadC1B8ne210108IZ4mainE3$_1JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 1 dereferenceable(1) %4)
          to label %7 unwind label %12

7:                                                ; preds = %0
  invoke void @_ZNSt3__16thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8) %1)
          to label %8 unwind label %16

8:                                                ; preds = %7
  invoke void @_ZNSt3__16thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8) %3)
          to label %9 unwind label %16

9:                                                ; preds = %8
  %10 = call noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  %11 = call noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  ret i32 0

12:                                               ; preds = %0
  %13 = landingpad { ptr, i32 }
          cleanup
  %14 = extractvalue { ptr, i32 } %13, 0
  %15 = extractvalue { ptr, i32 } %13, 1
  br label %21

16:                                               ; preds = %8, %7
  %17 = landingpad { ptr, i32 }
          cleanup
  %18 = extractvalue { ptr, i32 } %17, 0
  %19 = extractvalue { ptr, i32 } %17, 1
  %20 = call noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  br label %21

21:                                               ; preds = %16, %12
  %.01 = phi i32 [ %19, %16 ], [ %15, %12 ]
  %.0 = phi ptr [ %18, %16 ], [ %14, %12 ]
  %22 = call noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  br label %23

23:                                               ; preds = %21
  %24 = insertvalue { ptr, i32 } poison, ptr %.0, 0
  %25 = insertvalue { ptr, i32 } %24, i32 %.01, 1
  resume { ptr, i32 } %25
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__16threadC1B8ne210108IZ4mainE3$_0JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #4 {
  %3 = call noundef ptr @"_ZNSt3__16threadC2B8ne210108IZ4mainE3$_0JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1)
  ret ptr %0
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__16threadC1B8ne210108IZ4mainE3$_1JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #4 {
  %3 = call noundef ptr @"_ZNSt3__16threadC2B8ne210108IZ4mainE3$_1JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1)
  ret ptr %0
}

declare i32 @__gxx_personality_v0(...)

declare void @_ZNSt3__16thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8)) #5

; Function Attrs: nounwind
declare noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull returned align 8 dereferenceable(8)) unnamed_addr #1

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__16threadC2B8ne210108IZ4mainE3$_0JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #4 personality ptr @__gxx_personality_v0 {
  %3 = alloca %"class.std::__1::unique_ptr", align 8
  %4 = alloca %"class.std::__1::unique_ptr.2", align 8
  %5 = call noalias noundef nonnull ptr @_Znwm(i64 noundef 8) #10
  %6 = invoke noundef ptr @_ZNSt3__115__thread_structC1Ev(ptr noundef nonnull align 8 dereferenceable(8) %5)
          to label %7 unwind label %20

7:                                                ; preds = %2
  %8 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108ILb1EvEEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef %5) #2
  %9 = invoke noalias noundef nonnull ptr @_Znwm(i64 noundef 8) #10
          to label %10 unwind label %24

10:                                               ; preds = %7
  %11 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEC1B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull align 8 dereferenceable(8) %9, ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 1 dereferenceable(1) %1) #2
  %12 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEEC1B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef %9) #2
  %13 = getelementptr inbounds nuw %"class.std::__1::thread", ptr %0, i32 0, i32 0
  %14 = call noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  %15 = invoke noundef i32 @_ZNSt3__122__libcpp_thread_createB8ne210108EPP17_opaque_pthread_tPFPvS3_ES3_(ptr noundef %13, ptr noundef @"_ZNSt3__114__thread_proxyB8ne210108INS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEEZ4mainE3$_0EEEEEPvS9_", ptr noundef %14)
          to label %16 unwind label %28

16:                                               ; preds = %10
  %17 = icmp eq i32 %15, 0
  br i1 %17, label %18, label %33

18:                                               ; preds = %16
  %19 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE7releaseB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  br label %35

20:                                               ; preds = %2
  %21 = landingpad { ptr, i32 }
          cleanup
  %22 = extractvalue { ptr, i32 } %21, 0
  %23 = extractvalue { ptr, i32 } %21, 1
  call void @_ZdlPvm(ptr noundef %5, i64 noundef 8) #11
  br label %40

24:                                               ; preds = %7
  %25 = landingpad { ptr, i32 }
          cleanup
  %26 = extractvalue { ptr, i32 } %25, 0
  %27 = extractvalue { ptr, i32 } %25, 1
  br label %38

28:                                               ; preds = %33, %10
  %29 = landingpad { ptr, i32 }
          cleanup
  %30 = extractvalue { ptr, i32 } %29, 0
  %31 = extractvalue { ptr, i32 } %29, 1
  %32 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  br label %38

33:                                               ; preds = %16
  invoke void @_ZNSt3__120__throw_system_errorEiPKc(i32 noundef %15, ptr noundef @.str) #12
          to label %34 unwind label %28

34:                                               ; preds = %33
  unreachable

35:                                               ; preds = %18
  %36 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  %37 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  ret ptr %0

38:                                               ; preds = %28, %24
  %.12 = phi ptr [ %30, %28 ], [ %26, %24 ]
  %.1 = phi i32 [ %31, %28 ], [ %27, %24 ]
  %39 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  br label %40

40:                                               ; preds = %38, %20
  %.01 = phi ptr [ %.12, %38 ], [ %22, %20 ]
  %.0 = phi i32 [ %.1, %38 ], [ %23, %20 ]
  %41 = insertvalue { ptr, i32 } poison, ptr %.01, 0
  %42 = insertvalue { ptr, i32 } %41, i32 %.0, 1
  resume { ptr, i32 } %42
}

; Function Attrs: nobuiltin allocsize(0)
declare noundef nonnull ptr @_Znwm(i64 noundef) #6

declare noundef ptr @_ZNSt3__115__thread_structC1Ev(ptr noundef nonnull returned align 8 dereferenceable(8)) unnamed_addr #5

; Function Attrs: nobuiltin nounwind
declare void @_ZdlPvm(ptr noundef, i64 noundef) #7

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108ILb1EvEEPS1_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #8 {
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108ILb1EvEEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEC1B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEC2B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEEC1B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #8 {
  %3 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEEC2B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef i32 @_ZNSt3__122__libcpp_thread_createB8ne210108EPP17_opaque_pthread_tPFPvS3_ES3_(ptr noundef %0, ptr noundef %1, ptr noundef %2) #4 {
  %4 = call i32 @pthread_create(ptr noundef %0, ptr noundef null, ptr noundef %1, ptr noundef %2)
  ret i32 %4
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__114__thread_proxyB8ne210108INS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEEZ4mainE3$_0EEEEEPvS9_"(ptr noundef %0) #4 personality ptr @__gxx_personality_v0 {
  %2 = alloca %"class.std::__1::unique_ptr.2", align 8
  %3 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEEC1B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr noundef %0) #2
  %4 = invoke noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__119__thread_local_dataEv()
          to label %5 unwind label %13

5:                                                ; preds = %1
  %6 = call noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  %7 = call noundef nonnull align 8 dereferenceable(8) ptr @"_ZNSt3__13getB8ne210108ILm0EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %6) #2
  %8 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %7) #2
  invoke void @_ZNSt3__121__thread_specific_ptrINS_15__thread_structEE11set_pointerEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef %8)
          to label %9 unwind label %13

9:                                                ; preds = %5
  %10 = call noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  invoke void @"_ZNSt3__116__thread_executeB8ne210108INS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0JETpTnmJEEEvRNS_5tupleIJT_T0_DpT1_EEENS_15__tuple_indicesIJXspT2_EEEE"(ptr noundef nonnull align 8 dereferenceable(8) %10)
          to label %11 unwind label %13

11:                                               ; preds = %9
  %12 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr null

13:                                               ; preds = %9, %5, %1
  %14 = landingpad { ptr, i32 }
          cleanup
  %15 = extractvalue { ptr, i32 } %14, 0
  %16 = extractvalue { ptr, i32 } %14, 1
  %17 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  br label %18

18:                                               ; preds = %13
  %19 = insertvalue { ptr, i32 } poison, ptr %15, 0
  %20 = insertvalue { ptr, i32 } %19, i32 %16, 1
  resume { ptr, i32 } %20
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon.3, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE7releaseB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon.3, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %struct.anon.3, ptr %5, i32 0, i32 0
  store ptr null, ptr %6, align 8
  ret ptr %4
}

; Function Attrs: noreturn
declare void @_ZNSt3__120__throw_system_errorEiPKc(i32 noundef, ptr noundef) #9

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED2B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED2B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108ILb1EvEEPS1_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon, ptr %3, i32 0, i32 0
  store ptr %1, ptr %4, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEC2B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %5 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EEC1B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EEC1B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EEC2B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EEC2B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = call noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EEC2B8ne210108IS5_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES6_EEEENS_16is_constructibleIS5_JSA_EEEEE5valueEiE4typeELi0EEEOSA_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  %5 = call noundef ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_0Lb1EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_"(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EEC2B8ne210108IS5_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES6_EEEENS_16is_constructibleIS5_JSA_EEEEE5valueEiE4typeELi0EEEOSA_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf", ptr %0, i32 0, i32 0
  %4 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108EOS4_(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_0Lb1EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_"(ptr noundef nonnull returned align 1 dereferenceable(1) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #8 {
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108EOS4_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #8 {
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108EOS4_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108EOS4_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon, ptr %3, i32 0, i32 0
  %5 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  store ptr %5, ptr %4, align 8
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %8 = call noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE11get_deleterB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  %9 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %struct.anon, ptr %5, i32 0, i32 0
  store ptr null, ptr %6, align 8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE11get_deleterB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  ret ptr %2
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEEC2B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon.3, ptr %3, i32 0, i32 0
  store ptr %1, ptr %4, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  ret ptr %0
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #5

declare noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__119__thread_local_dataEv() #5

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr void @_ZNSt3__121__thread_specific_ptrINS_15__thread_structEE11set_pointerEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #4 {
  %3 = getelementptr inbounds nuw %"class.std::__1::__thread_specific_ptr", ptr %0, i32 0, i32 0
  %4 = load i64, ptr %3, align 8
  %5 = call noundef i32 @_ZNSt3__116__libcpp_tls_setB8ne210108EmPv(i64 noundef %4, ptr noundef %1)
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef nonnull align 8 dereferenceable(8) ptr @"_ZNSt3__13getB8ne210108ILm0EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = call noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr %3
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal void @"_ZNSt3__116__thread_executeB8ne210108INS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0JETpTnmJEEEvRNS_5tupleIJT_T0_DpT1_EEENS_15__tuple_indicesIJXspT2_EEEE"(ptr noundef nonnull align 8 dereferenceable(8) %0) #4 {
  %2 = call noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__13getB8ne210108ILm1EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  call void @"_ZNSt3__18__invokeB8ne210108IJZ4mainE3$_0EEENS_20__invoke_result_implIvJDpT_EE4typeEDpOS3_"(ptr noundef nonnull align 1 dereferenceable(1) %2)
  ret void
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef i32 @_ZNSt3__116__libcpp_tls_setB8ne210108EmPv(i64 noundef %0, ptr noundef %1) #4 {
  %3 = call i32 @pthread_setspecific(i64 noundef %0, ptr noundef %1)
  ret i32 %3
}

declare i32 @pthread_setspecific(i64 noundef, ptr noundef) #5

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf", ptr %0, i32 0, i32 0
  ret ptr %2
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal void @"_ZNSt3__18__invokeB8ne210108IJZ4mainE3$_0EEENS_20__invoke_result_implIvJDpT_EE4typeEDpOS3_"(ptr noundef nonnull align 1 dereferenceable(1) %0) #4 {
  call void @"_ZZ4mainENK3$_0clEv"(ptr noundef nonnull align 1 dereferenceable(1) %0)
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__13getB8ne210108ILm1EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = call noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_0Lb1EE3getB8ne210108Ev"(ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %3
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal void @"_ZZ4mainENK3$_0clEv"(ptr noundef nonnull align 1 dereferenceable(1) %0) #4 personality ptr @__gxx_personality_v0 {
  %2 = alloca %"class.std::__1::lock_guard", align 8
  %3 = alloca %"class.std::__1::lock_guard", align 8
  %4 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC1B8ne210108ERS1_(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr noundef nonnull align 8 dereferenceable(64) @a)
  %5 = invoke noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC1B8ne210108ERS1_(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 8 dereferenceable(64) @b)
          to label %6 unwind label %11

6:                                                ; preds = %1
  %7 = load i32, ptr @x, align 4
  %8 = add nsw i32 %7, 1
  store i32 %8, ptr @x, align 4
  %9 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  %10 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret void

11:                                               ; preds = %1
  %12 = landingpad { ptr, i32 }
          cleanup
  %13 = extractvalue { ptr, i32 } %12, 0
  %14 = extractvalue { ptr, i32 } %12, 1
  %15 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  br label %16

16:                                               ; preds = %11
  %17 = insertvalue { ptr, i32 } poison, ptr %13, 0
  %18 = insertvalue { ptr, i32 } %17, i32 %14, 1
  resume { ptr, i32 } %18
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC1B8ne210108ERS1_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(64) %1) unnamed_addr #4 {
  %3 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC2B8ne210108ERS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(64) %1)
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED2B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC2B8ne210108ERS1_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(64) %1) unnamed_addr #4 {
  %3 = getelementptr inbounds nuw %"class.std::__1::lock_guard", ptr %0, i32 0, i32 0
  store ptr %1, ptr %3, align 8
  %4 = getelementptr inbounds nuw %"class.std::__1::lock_guard", ptr %0, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8, !nonnull !6, !align !7
  call void @_ZNSt3__15mutex4lockEv(ptr noundef nonnull align 8 dereferenceable(64) %5)
  ret ptr %0
}

declare void @_ZNSt3__15mutex4lockEv(ptr noundef nonnull align 8 dereferenceable(64)) #5

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED2B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::lock_guard", ptr %0, i32 0, i32 0
  %3 = load ptr, ptr %2, align 8, !nonnull !6, !align !7
  call void @_ZNSt3__15mutex6unlockEv(ptr noundef nonnull align 8 dereferenceable(64) %3) #2
  ret ptr %0
}

; Function Attrs: nounwind
declare void @_ZNSt3__15mutex6unlockEv(ptr noundef nonnull align 8 dereferenceable(64)) #1

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_0Lb1EE3getB8ne210108Ev"(ptr noundef nonnull align 1 dereferenceable(1) %0) #8 {
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEED2B8ne210108Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  call void @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE5resetB8ne210108EPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef null) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal void @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EEENS3_IS7_EEE5resetB8ne210108EPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon.3, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %struct.anon.3, ptr %6, i32 0, i32 0
  store ptr %1, ptr %7, align 8
  %8 = icmp ne ptr %5, null
  br i1 %8, label %9, label %11

9:                                                ; preds = %2
  %10 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.2", ptr %0, i32 0, i32 0
  call void @"_ZNKSt3__114default_deleteINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS0_IS3_EEEEZ4mainE3$_0EEEEclB8ne210108EPS7_"(ptr noundef nonnull align 1 dereferenceable(1) %10, ptr noundef %5) #2
  br label %11

11:                                               ; preds = %9, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal void @"_ZNKSt3__114default_deleteINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS0_IS3_EEEEZ4mainE3$_0EEEEclB8ne210108EPS7_"(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %1) #8 {
  %3 = icmp eq ptr %1, null
  br i1 %3, label %6, label %4

4:                                                ; preds = %2
  %5 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EED1Ev"(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  call void @_ZdlPvm(ptr noundef %1, i64 noundef 8) #11
  br label %6

6:                                                ; preds = %4, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EED1Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EED2Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_0EED2Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EED1Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EED1Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EED2Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_0EED2Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EED2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EED2Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf", ptr %0, i32 0, i32 0
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED2B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  call void @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE5resetB8ne210108EPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef null) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden void @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE5resetB8ne210108EPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %struct.anon, ptr %6, i32 0, i32 0
  store ptr %1, ptr %7, align 8
  %8 = icmp ne ptr %5, null
  br i1 %8, label %9, label %11

9:                                                ; preds = %2
  %10 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  call void @_ZNKSt3__114default_deleteINS_15__thread_structEEclB8ne210108EPS1_(ptr noundef nonnull align 1 dereferenceable(1) %10, ptr noundef %5) #2
  br label %11

11:                                               ; preds = %9, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden void @_ZNKSt3__114default_deleteINS_15__thread_structEEclB8ne210108EPS1_(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %1) #8 {
  %3 = icmp eq ptr %1, null
  br i1 %3, label %6, label %4

4:                                                ; preds = %2
  %5 = call noundef ptr @_ZNSt3__115__thread_structD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  call void @_ZdlPvm(ptr noundef %1, i64 noundef 8) #11
  br label %6

6:                                                ; preds = %4, %2
  ret void
}

; Function Attrs: nounwind
declare noundef ptr @_ZNSt3__115__thread_structD1Ev(ptr noundef nonnull returned align 8 dereferenceable(8)) unnamed_addr #1

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__16threadC2B8ne210108IZ4mainE3$_1JETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS4_DpOT0_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #4 personality ptr @__gxx_personality_v0 {
  %3 = alloca %"class.std::__1::unique_ptr", align 8
  %4 = alloca %"class.std::__1::unique_ptr.11", align 8
  %5 = call noalias noundef nonnull ptr @_Znwm(i64 noundef 8) #10
  %6 = invoke noundef ptr @_ZNSt3__115__thread_structC1Ev(ptr noundef nonnull align 8 dereferenceable(8) %5)
          to label %7 unwind label %20

7:                                                ; preds = %2
  %8 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108ILb1EvEEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef %5) #2
  %9 = invoke noalias noundef nonnull ptr @_Znwm(i64 noundef 8) #10
          to label %10 unwind label %24

10:                                               ; preds = %7
  %11 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEC1B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull align 8 dereferenceable(8) %9, ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 1 dereferenceable(1) %1) #2
  %12 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEEC1B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef %9) #2
  %13 = getelementptr inbounds nuw %"class.std::__1::thread", ptr %0, i32 0, i32 0
  %14 = call noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  %15 = invoke noundef i32 @_ZNSt3__122__libcpp_thread_createB8ne210108EPP17_opaque_pthread_tPFPvS3_ES3_(ptr noundef %13, ptr noundef @"_ZNSt3__114__thread_proxyB8ne210108INS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEEZ4mainE3$_1EEEEEPvS9_", ptr noundef %14)
          to label %16 unwind label %28

16:                                               ; preds = %10
  %17 = icmp eq i32 %15, 0
  br i1 %17, label %18, label %33

18:                                               ; preds = %16
  %19 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE7releaseB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  br label %35

20:                                               ; preds = %2
  %21 = landingpad { ptr, i32 }
          cleanup
  %22 = extractvalue { ptr, i32 } %21, 0
  %23 = extractvalue { ptr, i32 } %21, 1
  call void @_ZdlPvm(ptr noundef %5, i64 noundef 8) #11
  br label %40

24:                                               ; preds = %7
  %25 = landingpad { ptr, i32 }
          cleanup
  %26 = extractvalue { ptr, i32 } %25, 0
  %27 = extractvalue { ptr, i32 } %25, 1
  br label %38

28:                                               ; preds = %33, %10
  %29 = landingpad { ptr, i32 }
          cleanup
  %30 = extractvalue { ptr, i32 } %29, 0
  %31 = extractvalue { ptr, i32 } %29, 1
  %32 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  br label %38

33:                                               ; preds = %16
  invoke void @_ZNSt3__120__throw_system_errorEiPKc(i32 noundef %15, ptr noundef @.str) #12
          to label %34 unwind label %28

34:                                               ; preds = %33
  unreachable

35:                                               ; preds = %18
  %36 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %4) #2
  %37 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  ret ptr %0

38:                                               ; preds = %28, %24
  %.12 = phi ptr [ %30, %28 ], [ %26, %24 ]
  %.1 = phi i32 [ %31, %28 ], [ %27, %24 ]
  %39 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  br label %40

40:                                               ; preds = %38, %20
  %.01 = phi ptr [ %.12, %38 ], [ %22, %20 ]
  %.0 = phi i32 [ %.1, %38 ], [ %23, %20 ]
  %41 = insertvalue { ptr, i32 } poison, ptr %.01, 0
  %42 = insertvalue { ptr, i32 } %41, i32 %.0, 1
  resume { ptr, i32 } %42
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEC1B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEC2B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEEC1B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #8 {
  %3 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEEC2B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__114__thread_proxyB8ne210108INS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEEZ4mainE3$_1EEEEEPvS9_"(ptr noundef %0) #4 personality ptr @__gxx_personality_v0 {
  %2 = alloca %"class.std::__1::unique_ptr.11", align 8
  %3 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEEC1B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr noundef %0) #2
  %4 = invoke noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__119__thread_local_dataEv()
          to label %5 unwind label %13

5:                                                ; preds = %1
  %6 = call noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  %7 = call noundef nonnull align 8 dereferenceable(8) ptr @"_ZNSt3__13getB8ne210108ILm0EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %6) #2
  %8 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %7) #2
  invoke void @_ZNSt3__121__thread_specific_ptrINS_15__thread_structEE11set_pointerEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef %8)
          to label %9 unwind label %13

9:                                                ; preds = %5
  %10 = call noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  invoke void @"_ZNSt3__116__thread_executeB8ne210108INS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1JETpTnmJEEEvRNS_5tupleIJT_T0_DpT1_EEENS_15__tuple_indicesIJXspT2_EEEE"(ptr noundef nonnull align 8 dereferenceable(8) %10)
          to label %11 unwind label %13

11:                                               ; preds = %9
  %12 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr null

13:                                               ; preds = %9, %5, %1
  %14 = landingpad { ptr, i32 }
          cleanup
  %15 = extractvalue { ptr, i32 } %14, 0
  %16 = extractvalue { ptr, i32 } %14, 1
  %17 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  br label %18

18:                                               ; preds = %13
  %19 = insertvalue { ptr, i32 } poison, ptr %15, 0
  %20 = insertvalue { ptr, i32 } %19, i32 %16, 1
  resume { ptr, i32 } %20
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE3getB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon.12, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE7releaseB8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon.12, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %struct.anon.12, ptr %5, i32 0, i32 0
  store ptr null, ptr %6, align 8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED1B8ne210108Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED2B8ne210108Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEC2B8ne210108IJS5_S6_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS7_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSD_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = getelementptr inbounds nuw %"class.std::__1::tuple.13", ptr %0, i32 0, i32 0
  %5 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EEC1B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EEC1B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EEC2B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EEC2B8ne210108IJLm0ELm1EEJS7_S8_ETpTnmJEJEJS7_S8_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSC_IJDpT2_EEEDpOT3_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2) unnamed_addr #8 {
  %4 = call noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EEC2B8ne210108IS5_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES6_EEEENS_16is_constructibleIS5_JSA_EEEEE5valueEiE4typeELi0EEEOSA_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  %5 = call noundef ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_1Lb1EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_"(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_1Lb1EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_"(ptr noundef nonnull returned align 1 dereferenceable(1) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #8 {
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEEC2B8ne210108ILb1EvEEPS7_"(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon.12, ptr %3, i32 0, i32 0
  store ptr %1, ptr %4, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef nonnull align 8 dereferenceable(8) ptr @"_ZNSt3__13getB8ne210108ILm0EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple.13", ptr %0, i32 0, i32 0
  %3 = call noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr %3
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal void @"_ZNSt3__116__thread_executeB8ne210108INS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1JETpTnmJEEEvRNS_5tupleIJT_T0_DpT1_EEENS_15__tuple_indicesIJXspT2_EEEE"(ptr noundef nonnull align 8 dereferenceable(8) %0) #4 {
  %2 = call noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__13getB8ne210108ILm1EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  call void @"_ZNSt3__18__invokeB8ne210108IJZ4mainE3$_1EEENS_20__invoke_result_implIvJDpT_EE4typeEDpOS3_"(ptr noundef nonnull align 1 dereferenceable(1) %2)
  ret void
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal void @"_ZNSt3__18__invokeB8ne210108IJZ4mainE3$_1EEENS_20__invoke_result_implIvJDpT_EE4typeEDpOS3_"(ptr noundef nonnull align 1 dereferenceable(1) %0) #4 {
  call void @"_ZZ4mainENK3$_1clEv"(ptr noundef nonnull align 1 dereferenceable(1) %0)
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__13getB8ne210108ILm1EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSB_"(ptr noundef nonnull align 8 dereferenceable(8) %0) #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple.13", ptr %0, i32 0, i32 0
  %3 = call noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_1Lb1EE3getB8ne210108Ev"(ptr noundef nonnull align 1 dereferenceable(1) %2) #2
  ret ptr %3
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define internal void @"_ZZ4mainENK3$_1clEv"(ptr noundef nonnull align 1 dereferenceable(1) %0) #4 personality ptr @__gxx_personality_v0 {
  %2 = alloca %"class.std::__1::lock_guard", align 8
  %3 = alloca %"class.std::__1::lock_guard", align 8
  %4 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC1B8ne210108ERS1_(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr noundef nonnull align 8 dereferenceable(64) @a)
  %5 = invoke noundef ptr @_ZNSt3__110lock_guardINS_5mutexEEC1B8ne210108ERS1_(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 8 dereferenceable(64) @b)
          to label %6 unwind label %11

6:                                                ; preds = %1
  %7 = load i32, ptr @x, align 4
  %8 = add nsw i32 %7, 1
  store i32 %8, ptr @x, align 4
  %9 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #2
  %10 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret void

11:                                               ; preds = %1
  %12 = landingpad { ptr, i32 }
          cleanup
  %13 = extractvalue { ptr, i32 } %12, 0
  %14 = extractvalue { ptr, i32 } %12, 1
  %15 = call noundef ptr @_ZNSt3__110lock_guardINS_5mutexEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  br label %16

16:                                               ; preds = %11
  %17 = insertvalue { ptr, i32 } poison, ptr %13, 0
  %18 = insertvalue { ptr, i32 } %17, i32 %14, 1
  resume { ptr, i32 } %18
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef nonnull align 1 dereferenceable(1) ptr @"_ZNSt3__112__tuple_leafILm1EZ4mainE3$_1Lb1EE3getB8ne210108Ev"(ptr noundef nonnull align 1 dereferenceable(1) %0) #8 {
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEED2B8ne210108Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  call void @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE5resetB8ne210108EPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef null) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal void @"_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EEENS3_IS7_EEE5resetB8ne210108EPS7_"(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #8 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon.12, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %struct.anon.12, ptr %6, i32 0, i32 0
  store ptr %1, ptr %7, align 8
  %8 = icmp ne ptr %5, null
  br i1 %8, label %9, label %11

9:                                                ; preds = %2
  %10 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.11", ptr %0, i32 0, i32 0
  call void @"_ZNKSt3__114default_deleteINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS0_IS3_EEEEZ4mainE3$_1EEEEclB8ne210108EPS7_"(ptr noundef nonnull align 1 dereferenceable(1) %10, ptr noundef %5) #2
  br label %11

11:                                               ; preds = %9, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal void @"_ZNKSt3__114default_deleteINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS0_IS3_EEEEZ4mainE3$_1EEEEclB8ne210108EPS7_"(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %1) #8 {
  %3 = icmp eq ptr %1, null
  br i1 %3, label %6, label %4

4:                                                ; preds = %2
  %5 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EED1Ev"(ptr noundef nonnull align 8 dereferenceable(8) %1) #2
  call void @_ZdlPvm(ptr noundef %1, i64 noundef 8) #11
  br label %6

6:                                                ; preds = %4, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EED1Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EED2Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEEZ4mainE3$_1EED2Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple.13", ptr %0, i32 0, i32 0
  %3 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EED1Ev"(ptr noundef nonnull align 8 dereferenceable(8) %2) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EED1Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EED2Ev"(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define internal noundef ptr @"_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEEZ4mainE3$_1EED2Ev"(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #8 {
  %2 = call noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EED2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #2
  ret ptr %0
}

; Function Attrs: noinline ssp uwtable(sync)
define internal void @_GLOBAL__sub_I_dl_cxx.cxx() #0 section "__TEXT,__StaticInit,regular,pure_instructions" {
  call void @__cxx_global_var_init()
  call void @__cxx_global_var_init.1()
  ret void
}

attributes #0 = { noinline ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #1 = { nounwind "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #2 = { nounwind }
attributes #3 = { mustprogress noinline norecurse ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #4 = { mustprogress noinline ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #5 = { "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #6 = { nobuiltin allocsize(0) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #7 = { nobuiltin nounwind "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #8 = { mustprogress noinline nounwind ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #9 = { noreturn "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #10 = { builtin allocsize(0) }
attributes #11 = { builtin nounwind }
attributes #12 = { noreturn }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 2, !"SDK Version", [2 x i32] [i32 15, i32 2]}
!1 = !{i32 1, !"wchar_size", i32 4}
!2 = !{i32 8, !"PIC Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 1}
!4 = !{i32 7, !"frame-pointer", i32 1}
!5 = !{!"Homebrew clang version 21.1.8"}
!6 = !{}
!7 = !{i64 8}
