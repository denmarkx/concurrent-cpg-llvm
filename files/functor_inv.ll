; ModuleID = 'functor_inv.ll'
source_filename = "functor_inv.cxx"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx15.2.0"

%"class.std::__1::thread" = type { ptr }
%struct.Test = type { i8 }
%"class.std::__1::unique_ptr" = type { %struct.anon }
%struct.anon = type { ptr }
%"class.std::__1::unique_ptr.0" = type { %struct.anon.1 }
%struct.anon.1 = type { ptr }
%"class.std::__1::tuple" = type { %"struct.std::__1::__tuple_impl" }
%"struct.std::__1::__tuple_impl" = type { %"class.std::__1::__tuple_leaf", %"class.std::__1::__tuple_leaf.3" }
%"class.std::__1::__tuple_leaf" = type { %"class.std::__1::unique_ptr" }
%"class.std::__1::__tuple_leaf.3" = type { ptr }
%"class.std::__1::__thread_specific_ptr" = type { i64 }

@.str = private unnamed_addr constant [26 x i8] c"thread constructor failed\00", align 1

; Function Attrs: mustprogress noinline norecurse ssp uwtable(sync)
define noundef i32 @main() #0 personality ptr @__gxx_personality_v0 {
  %1 = alloca i32, align 4
  %2 = alloca %"class.std::__1::thread", align 8
  %3 = alloca %struct.Test, align 1
  %4 = alloca ptr, align 8
  store i32 0, ptr %1, align 4
  store ptr %1, ptr %4, align 8
  %5 = call noundef ptr @_ZNSt3__16threadC1B8ne210108I4TestJPiETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS5_DpOT0_(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr noundef nonnull align 1 dereferenceable(1) %3, ptr noundef nonnull align 8 dereferenceable(8) %4)
  store i32 2, ptr %1, align 4
  invoke void @_ZNSt3__16thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8) %2)
          to label %6 unwind label %9

6:                                                ; preds = %0
  %7 = load i32, ptr %1, align 4
  %8 = call noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  ret i32 %7

9:                                                ; preds = %0
  %10 = landingpad { ptr, i32 }
          cleanup
  %11 = extractvalue { ptr, i32 } %10, 0
  %12 = extractvalue { ptr, i32 } %10, 1
  %13 = call noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  br label %14

14:                                               ; preds = %9
  %15 = insertvalue { ptr, i32 } poison, ptr %11, 0
  %16 = insertvalue { ptr, i32 } %15, i32 %12, 1
  resume { ptr, i32 } %16
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__16threadC1B8ne210108I4TestJPiETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS5_DpOT0_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1, ptr noundef nonnull align 8 dereferenceable(8) %2) unnamed_addr #1 {
  %4 = call noundef ptr @_ZNSt3__16threadC2B8ne210108I4TestJPiETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS5_DpOT0_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1, ptr noundef nonnull align 8 dereferenceable(8) %2)
  ret ptr %0
}

declare void @_ZNSt3__16thread4joinEv(ptr noundef nonnull align 8 dereferenceable(8)) #2

declare i32 @__gxx_personality_v0(...)

; Function Attrs: nounwind
declare noundef ptr @_ZNSt3__16threadD1Ev(ptr noundef nonnull returned align 8 dereferenceable(8)) unnamed_addr #3

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__16threadC2B8ne210108I4TestJPiETnNS_9enable_ifIXntsr7is_sameIu14__remove_cvrefIT_ES0_EE5valueEiE4typeELi0EEEOS5_DpOT0_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 1 dereferenceable(1) %1, ptr noundef nonnull align 8 dereferenceable(8) %2) unnamed_addr #1 personality ptr @__gxx_personality_v0 {
  %4 = alloca %"class.std::__1::unique_ptr", align 8
  %5 = alloca %"class.std::__1::unique_ptr.0", align 8
  %6 = call noalias noundef nonnull ptr @_Znwm(i64 noundef 8) #9
  %7 = invoke noundef ptr @_ZNSt3__115__thread_structC1Ev(ptr noundef nonnull align 8 dereferenceable(8) %6)
          to label %8 unwind label %21

8:                                                ; preds = %3
  %9 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108ILb1EvEEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef %6) #8
  %10 = invoke noalias noundef nonnull ptr @_Znwm(i64 noundef 16) #9
          to label %11 unwind label %25

11:                                               ; preds = %8
  %12 = call noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEC1B8ne210108IJS5_S6_S7_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS8_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSE_(ptr noundef nonnull align 8 dereferenceable(16) %10, ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef nonnull align 1 dereferenceable(1) %1, ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  %13 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEEC1B8ne210108ILb1EvEEPS8_(ptr noundef nonnull align 8 dereferenceable(8) %5, ptr noundef %10) #8
  %14 = getelementptr inbounds nuw %"class.std::__1::thread", ptr %0, i32 0, i32 0
  %15 = call noundef ptr @_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %5) #8
  %16 = invoke noundef i32 @_ZNSt3__122__libcpp_thread_createB8ne210108EPP17_opaque_pthread_tPFPvS3_ES3_(ptr noundef %14, ptr noundef @_ZNSt3__114__thread_proxyB8ne210108INS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEE4TestPiEEEEEPvSA_, ptr noundef %15)
          to label %17 unwind label %29

17:                                               ; preds = %11
  %18 = icmp eq i32 %16, 0
  br i1 %18, label %19, label %34

19:                                               ; preds = %17
  %20 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %5) #8
  br label %36

21:                                               ; preds = %3
  %22 = landingpad { ptr, i32 }
          cleanup
  %23 = extractvalue { ptr, i32 } %22, 0
  %24 = extractvalue { ptr, i32 } %22, 1
  call void @_ZdlPvm(ptr noundef %6, i64 noundef 8) #10
  br label %41

25:                                               ; preds = %8
  %26 = landingpad { ptr, i32 }
          cleanup
  %27 = extractvalue { ptr, i32 } %26, 0
  %28 = extractvalue { ptr, i32 } %26, 1
  br label %39

29:                                               ; preds = %34, %11
  %30 = landingpad { ptr, i32 }
          cleanup
  %31 = extractvalue { ptr, i32 } %30, 0
  %32 = extractvalue { ptr, i32 } %30, 1
  %33 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %5) #8
  br label %39

34:                                               ; preds = %17
  invoke void @_ZNSt3__120__throw_system_errorEiPKc(i32 noundef %16, ptr noundef @.str) #11
          to label %35 unwind label %29

35:                                               ; preds = %34
  unreachable

36:                                               ; preds = %19
  %37 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %5) #8
  %38 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %4) #8
  ret ptr %0

39:                                               ; preds = %29, %25
  %.12 = phi ptr [ %31, %29 ], [ %27, %25 ]
  %.1 = phi i32 [ %32, %29 ], [ %28, %25 ]
  %40 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %4) #8
  br label %41

41:                                               ; preds = %39, %21
  %.01 = phi ptr [ %.12, %39 ], [ %23, %21 ]
  %.0 = phi i32 [ %.1, %39 ], [ %24, %21 ]
  %42 = insertvalue { ptr, i32 } poison, ptr %.01, 0
  %43 = insertvalue { ptr, i32 } %42, i32 %.0, 1
  resume { ptr, i32 } %43
}

; Function Attrs: nobuiltin allocsize(0)
declare noundef nonnull ptr @_Znwm(i64 noundef) #4

declare noundef ptr @_ZNSt3__115__thread_structC1Ev(ptr noundef nonnull returned align 8 dereferenceable(8)) unnamed_addr #2

; Function Attrs: nobuiltin nounwind
declare void @_ZdlPvm(ptr noundef, i64 noundef) #5

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108ILb1EvEEPS1_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #6 {
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108ILb1EvEEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEC1B8ne210108IJS5_S6_S7_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS8_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSE_(ptr noundef nonnull returned align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) unnamed_addr #6 {
  %5 = call noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEC2B8ne210108IJS5_S6_S7_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS8_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSE_(ptr noundef nonnull align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEEC1B8ne210108ILb1EvEEPS8_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #6 {
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEEC2B8ne210108ILb1EvEEPS8_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef i32 @_ZNSt3__122__libcpp_thread_createB8ne210108EPP17_opaque_pthread_tPFPvS3_ES3_(ptr noundef %0, ptr noundef %1, ptr noundef %2) #1 {
  %4 = call i32 @pthread_create(ptr noundef %0, ptr noundef null, ptr noundef %1, ptr noundef %2)
  ret i32 %4
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__114__thread_proxyB8ne210108INS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEE4TestPiEEEEEPvSA_(ptr noundef %0) #1 personality ptr @__gxx_personality_v0 {
  %2 = alloca %"class.std::__1::unique_ptr.0", align 8
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEEC1B8ne210108ILb1EvEEPS8_(ptr noundef nonnull align 8 dereferenceable(8) %2, ptr noundef %0) #8
  %4 = invoke noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__119__thread_local_dataEv()
          to label %5 unwind label %13

5:                                                ; preds = %1
  %6 = call noundef ptr @_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  %7 = call noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__13getB8ne210108ILm0EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSC_(ptr noundef nonnull align 8 dereferenceable(16) %6) #8
  %8 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %7) #8
  invoke void @_ZNSt3__121__thread_specific_ptrINS_15__thread_structEE11set_pointerEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %4, ptr noundef %8)
          to label %9 unwind label %13

9:                                                ; preds = %5
  %10 = call noundef ptr @_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  invoke void @_ZNSt3__116__thread_executeB8ne210108INS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestJPiEJLm2EEEEvRNS_5tupleIJT_T0_DpT1_EEENS_15__tuple_indicesIJXspT2_EEEE(ptr noundef nonnull align 8 dereferenceable(16) %10)
          to label %11 unwind label %13

11:                                               ; preds = %9
  %12 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  ret ptr null

13:                                               ; preds = %9, %5, %1
  %14 = landingpad { ptr, i32 }
          cleanup
  %15 = extractvalue { ptr, i32 } %14, 0
  %16 = extractvalue { ptr, i32 } %14, 1
  %17 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  br label %18

18:                                               ; preds = %13
  %19 = insertvalue { ptr, i32 } poison, ptr %15, 0
  %20 = insertvalue { ptr, i32 } %19, i32 %16, 1
  resume { ptr, i32 } %20
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNKSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon.1, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon.1, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %struct.anon.1, ptr %5, i32 0, i32 0
  store ptr null, ptr %6, align 8
  ret ptr %4
}

; Function Attrs: noreturn
declare void @_ZNSt3__120__throw_system_errorEiPKc(i32 noundef, ptr noundef) #7

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED1B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #6 {
  %2 = call noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED2B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #6 {
  %2 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED2B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108ILb1EvEEPS1_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #6 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon, ptr %3, i32 0, i32 0
  store ptr %1, ptr %4, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEC2B8ne210108IJS5_S6_S7_ETnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXeqsZT_sZT_EEENS8_17_EnableUTypesCtorIJDpT_EEEEE5valueEiE4typeELi0EEEDpOSE_(ptr noundef nonnull returned align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) unnamed_addr #6 {
  %5 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %6 = call noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEEC1B8ne210108IJLm0ELm1ELm2EEJS7_S8_S9_ETpTnmJEJEJS7_S8_S9_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSD_IJDpT2_EEEDpOT3_(ptr noundef nonnull align 8 dereferenceable(16) %5, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEEC1B8ne210108IJLm0ELm1ELm2EEJS7_S8_S9_ETpTnmJEJEJS7_S8_S9_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSD_IJDpT2_EEEDpOT3_(ptr noundef nonnull returned align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) unnamed_addr #6 {
  %5 = call noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEEC2B8ne210108IJLm0ELm1ELm2EEJS7_S8_S9_ETpTnmJEJEJS7_S8_S9_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSD_IJDpT2_EEEDpOT3_(ptr noundef nonnull align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEEC2B8ne210108IJLm0ELm1ELm2EEJS7_S8_S9_ETpTnmJEJEJS7_S8_S9_EEENS1_IJXspT_EEEENS_13__tuple_typesIJDpT0_EEENS1_IJXspT1_EEEENSD_IJDpT2_EEEDpOT3_(ptr noundef nonnull returned align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(8) %1, ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3) unnamed_addr #6 {
  %5 = call noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EEC2B8ne210108IS5_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES6_EEEENS_16is_constructibleIS5_JSA_EEEEE5valueEiE4typeELi0EEEOSA_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #8
  %6 = call noundef ptr @_ZNSt3__112__tuple_leafILm1E4TestLb1EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef nonnull align 1 dereferenceable(1) %2) #8
  %7 = getelementptr inbounds i8, ptr %0, i64 8
  %8 = call noundef ptr @_ZNSt3__112__tuple_leafILm2EPiLb0EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_(ptr noundef nonnull align 8 dereferenceable(8) %7, ptr noundef nonnull align 8 dereferenceable(8) %3) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EEC2B8ne210108IS5_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES6_EEEENS_16is_constructibleIS5_JSA_EEEEE5valueEiE4typeELi0EEEOSA_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #6 {
  %3 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf", ptr %0, i32 0, i32 0
  %4 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108EOS4_(ptr noundef nonnull align 8 dereferenceable(8) %3, ptr noundef nonnull align 8 dereferenceable(8) %1) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__112__tuple_leafILm1E4TestLb1EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_(ptr noundef nonnull returned align 1 dereferenceable(1) %0, ptr noundef nonnull align 1 dereferenceable(1) %1) unnamed_addr #6 {
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__112__tuple_leafILm2EPiLb0EEC2B8ne210108IS1_TnNS_9enable_ifIXsr4_AndINS_17integral_constantIbXntu9__is_sameu14__remove_cvrefIT_ES2_EEEENS_16is_constructibleIS1_JS6_EEEEE5valueEiE4typeELi0EEEOS6_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #6 {
  %3 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf.3", ptr %0, i32 0, i32 0
  %4 = load ptr, ptr %1, align 8
  store ptr %4, ptr %3, align 8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC1B8ne210108EOS4_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #6 {
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108EOS4_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEEC2B8ne210108EOS4_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) unnamed_addr #6 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon, ptr %3, i32 0, i32 0
  %5 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #8
  store ptr %5, ptr %4, align 8
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %8 = call noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE11get_deleterB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #8
  %9 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE7releaseB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds nuw %struct.anon, ptr %2, i32 0, i32 0
  %4 = load ptr, ptr %3, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %struct.anon, ptr %5, i32 0, i32 0
  store ptr null, ptr %6, align 8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE11get_deleterB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::unique_ptr", ptr %0, i32 0, i32 0
  ret ptr %2
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEEC2B8ne210108ILb1EvEEPS8_(ptr noundef nonnull returned align 8 dereferenceable(8) %0, ptr noundef %1) unnamed_addr #6 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon.1, ptr %3, i32 0, i32 0
  store ptr %1, ptr %4, align 8
  %5 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  ret ptr %0
}

declare i32 @pthread_create(ptr noundef, ptr noundef, ptr noundef, ptr noundef) #2

declare noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__119__thread_local_dataEv() #2

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr void @_ZNSt3__121__thread_specific_ptrINS_15__thread_structEE11set_pointerEPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #1 {
  %3 = getelementptr inbounds nuw %"class.std::__1::__thread_specific_ptr", ptr %0, i32 0, i32 0
  %4 = load i64, ptr %3, align 8
  %5 = call noundef i32 @_ZNSt3__116__libcpp_tls_setB8ne210108EmPv(i64 noundef %4, ptr noundef %1)
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__13getB8ne210108ILm0EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSC_(ptr noundef nonnull align 8 dereferenceable(16) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = call noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  ret ptr %3
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden void @_ZNSt3__116__thread_executeB8ne210108INS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestJPiEJLm2EEEEvRNS_5tupleIJT_T0_DpT1_EEENS_15__tuple_indicesIJXspT2_EEEE(ptr noundef nonnull align 8 dereferenceable(16) %0) #1 {
  %2 = call noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__13getB8ne210108ILm1EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSC_(ptr noundef nonnull align 8 dereferenceable(16) %0) #8
  %3 = call noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__13getB8ne210108ILm2EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSC_(ptr noundef nonnull align 8 dereferenceable(16) %0) #8
  call void @_ZNSt3__18__invokeB8ne210108IJ4TestPiEEENS_20__invoke_result_implIvJDpT_EE4typeEDpOS4_(ptr noundef nonnull align 1 dereferenceable(1) %2, ptr noundef nonnull align 8 dereferenceable(8) %3)
  ret void
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden noundef i32 @_ZNSt3__116__libcpp_tls_setB8ne210108EmPv(i64 noundef %0, ptr noundef %1) #1 {
  %3 = call i32 @pthread_setspecific(i64 noundef %0, ptr noundef %1)
  ret i32 %3
}

declare i32 @pthread_setspecific(i64 noundef, ptr noundef) #2

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf", ptr %0, i32 0, i32 0
  ret ptr %2
}

; Function Attrs: mustprogress noinline ssp uwtable(sync)
define linkonce_odr hidden void @_ZNSt3__18__invokeB8ne210108IJ4TestPiEEENS_20__invoke_result_implIvJDpT_EE4typeEDpOS4_(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef nonnull align 8 dereferenceable(8) %1) #1 {
  %3 = load ptr, ptr %1, align 8
  call void @_ZN4TestclEPi(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %3)
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__13getB8ne210108ILm1EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSC_(ptr noundef nonnull align 8 dereferenceable(16) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = call noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__112__tuple_leafILm1E4TestLb1EE3getB8ne210108Ev(ptr noundef nonnull align 1 dereferenceable(1) %2) #8
  ret ptr %3
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__13getB8ne210108ILm2EJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEERNS_13tuple_elementIXT_ENS_5tupleIJDpT0_EEEE4typeERSC_(ptr noundef nonnull align 8 dereferenceable(16) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = getelementptr inbounds i8, ptr %2, i64 8
  %4 = call noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm2EPiLb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %3) #8
  ret ptr %4
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr void @_ZN4TestclEPi(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %1) #6 {
  store i32 1, ptr %1, align 4
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 1 dereferenceable(1) ptr @_ZNSt3__112__tuple_leafILm1E4TestLb1EE3getB8ne210108Ev(ptr noundef nonnull align 1 dereferenceable(1) %0) #6 {
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef nonnull align 8 dereferenceable(8) ptr @_ZNSt3__112__tuple_leafILm2EPiLb0EE3getB8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf.3", ptr %0, i32 0, i32 0
  ret ptr %2
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEED2B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #6 {
  call void @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE5resetB8ne210108EPS8_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef null) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden void @_ZNSt3__110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEEENS3_IS8_EEE5resetB8ne210108EPS8_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #6 {
  %3 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %4 = getelementptr inbounds nuw %struct.anon.1, ptr %3, i32 0, i32 0
  %5 = load ptr, ptr %4, align 8
  %6 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  %7 = getelementptr inbounds nuw %struct.anon.1, ptr %6, i32 0, i32 0
  store ptr %1, ptr %7, align 8
  %8 = icmp ne ptr %5, null
  br i1 %8, label %9, label %11

9:                                                ; preds = %2
  %10 = getelementptr inbounds nuw %"class.std::__1::unique_ptr.0", ptr %0, i32 0, i32 0
  call void @_ZNKSt3__114default_deleteINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS0_IS3_EEEE4TestPiEEEEclB8ne210108EPS8_(ptr noundef nonnull align 1 dereferenceable(1) %10, ptr noundef %5) #8
  br label %11

11:                                               ; preds = %9, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden void @_ZNKSt3__114default_deleteINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS0_IS3_EEEE4TestPiEEEEclB8ne210108EPS8_(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %1) #6 {
  %3 = icmp eq ptr %1, null
  br i1 %3, label %6, label %4

4:                                                ; preds = %2
  %5 = call noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEED1Ev(ptr noundef nonnull align 8 dereferenceable(16) %1) #8
  call void @_ZdlPvm(ptr noundef %1, i64 noundef 16) #10
  br label %6

6:                                                ; preds = %4, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEED1Ev(ptr noundef nonnull returned align 8 dereferenceable(16) %0) unnamed_addr #6 {
  %2 = call noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEED2Ev(ptr noundef nonnull align 8 dereferenceable(16) %0) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__15tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEE4TestPiEED2Ev(ptr noundef nonnull returned align 8 dereferenceable(16) %0) unnamed_addr #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::tuple", ptr %0, i32 0, i32 0
  %3 = call noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEED1Ev(ptr noundef nonnull align 8 dereferenceable(16) %2) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEED1Ev(ptr noundef nonnull returned align 8 dereferenceable(16) %0) unnamed_addr #6 {
  %2 = call noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEED2Ev(ptr noundef nonnull align 8 dereferenceable(16) %0) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_implINS_15__tuple_indicesIJLm0ELm1ELm2EEEEJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS4_EEEE4TestPiEED2Ev(ptr noundef nonnull returned align 8 dereferenceable(16) %0) unnamed_addr #6 {
  %2 = call noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EED2Ev(ptr noundef nonnull align 8 dereferenceable(8) %0) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr noundef ptr @_ZNSt3__112__tuple_leafILm0ENS_10unique_ptrINS_15__thread_structENS_14default_deleteIS2_EEEELb0EED2Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #6 {
  %2 = getelementptr inbounds nuw %"class.std::__1::__tuple_leaf", ptr %0, i32 0, i32 0
  %3 = call noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED1B8ne210108Ev(ptr noundef nonnull align 8 dereferenceable(8) %2) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden noundef ptr @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED2B8ne210108Ev(ptr noundef nonnull returned align 8 dereferenceable(8) %0) unnamed_addr #6 {
  call void @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE5resetB8ne210108EPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef null) #8
  ret ptr %0
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden void @_ZNSt3__110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEE5resetB8ne210108EPS1_(ptr noundef nonnull align 8 dereferenceable(8) %0, ptr noundef %1) #6 {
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
  call void @_ZNKSt3__114default_deleteINS_15__thread_structEEclB8ne210108EPS1_(ptr noundef nonnull align 1 dereferenceable(1) %10, ptr noundef %5) #8
  br label %11

11:                                               ; preds = %9, %2
  ret void
}

; Function Attrs: mustprogress noinline nounwind ssp uwtable(sync)
define linkonce_odr hidden void @_ZNKSt3__114default_deleteINS_15__thread_structEEclB8ne210108EPS1_(ptr noundef nonnull align 1 dereferenceable(1) %0, ptr noundef %1) #6 {
  %3 = icmp eq ptr %1, null
  br i1 %3, label %6, label %4

4:                                                ; preds = %2
  %5 = call noundef ptr @_ZNSt3__115__thread_structD1Ev(ptr noundef nonnull align 8 dereferenceable(8) %1) #8
  call void @_ZdlPvm(ptr noundef %1, i64 noundef 8) #10
  br label %6

6:                                                ; preds = %4, %2
  ret void
}

; Function Attrs: nounwind
declare noundef ptr @_ZNSt3__115__thread_structD1Ev(ptr noundef nonnull returned align 8 dereferenceable(8)) unnamed_addr #3

attributes #0 = { mustprogress noinline norecurse ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #1 = { mustprogress noinline ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #2 = { "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #3 = { nounwind "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #4 = { nobuiltin allocsize(0) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #5 = { nobuiltin nounwind "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #6 = { mustprogress noinline nounwind ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #7 = { noreturn "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a" }
attributes #8 = { nounwind }
attributes #9 = { builtin allocsize(0) }
attributes #10 = { builtin nounwind }
attributes #11 = { noreturn }

!llvm.module.flags = !{!0, !1, !2, !3, !4}
!llvm.ident = !{!5}

!0 = !{i32 2, !"SDK Version", [2 x i32] [i32 15, i32 2]}
!1 = !{i32 1, !"wchar_size", i32 4}
!2 = !{i32 8, !"PIC Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 1}
!4 = !{i32 7, !"frame-pointer", i32 1}
!5 = !{!"Homebrew clang version 21.1.8"}
