; ModuleID = 'files/thread.ll'
source_filename = "thread.e2fef95663fcbd76-cgu.0"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%"core::sync::atomic::AtomicUsize" = type { i64 }
%"alloc::boxed::Box<dyn core::ops::function::FnOnce() + core::marker::Send>" = type { %"core::ptr::unique::Unique<dyn core::ops::function::FnOnce() + core::marker::Send>", %"alloc::alloc::Global" }
%"core::ptr::unique::Unique<dyn core::ops::function::FnOnce() + core::marker::Send>" = type { %"core::ptr::non_null::NonNull<dyn core::ops::function::FnOnce() + core::marker::Send>", %"core::marker::PhantomData<dyn core::ops::function::FnOnce() + core::marker::Send>" }
%"core::ptr::non_null::NonNull<dyn core::ops::function::FnOnce() + core::marker::Send>" = type { { ptr, ptr } }
%"core::marker::PhantomData<dyn core::ops::function::FnOnce() + core::marker::Send>" = type {}
%"alloc::alloc::Global" = type {}

@alloc_fa017189c529f9a37ad81f1b7f28d734 = private unnamed_addr constant <{ [97 x i8] }> <{ [97 x i8] c"unsafe precondition(s) violated: slice::get_unchecked requires that the range is within the slice" }>, align 1
@alloc_8d68fcbc011419193bd208f22e2789d1 = private unnamed_addr constant <{ [28 x i8] }> <{ [28 x i8] c"failed to write whole buffer" }>, align 1
@alloc_0c6bd0c1dc63d8d7fb1eb0c800f5dec2 = private unnamed_addr constant <{ ptr, [9 x i8], [7 x i8] }> <{ ptr @alloc_8d68fcbc011419193bd208f22e2789d1, [9 x i8] c"\1C\00\00\00\00\00\00\00\17", [7 x i8] undef }>, align 8
@alloc_017b5920810a94c1d643e8c4bdb825f0 = private unnamed_addr constant <{ [73 x i8] }> <{ [73 x i8] c"/rustc/05f9846f893b09a1be1fc8560e33fc3c815cfecb/library/std/src/io/mod.rs" }>, align 1
@alloc_00571b400811b4c8c48fdddc5f7b06fa = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_017b5920810a94c1d643e8c4bdb825f0, [16 x i8] c"I\00\00\00\00\00\00\00\E0\06\00\00$\00\00\00" }>, align 8
@vtable.0 = private unnamed_addr constant <{ ptr, [16 x i8], ptr, ptr, ptr }> <{ ptr @"_ZN4core3ptr97drop_in_place$LT$std..io..Write..write_fmt..Adapter$LT$std..sys..pal..unix..stdio..Stderr$GT$$GT$17h3feb79a655d2cd34E", [16 x i8] c"\10\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN80_$LT$std..io..Write..write_fmt..Adapter$LT$T$GT$$u20$as$u20$core..fmt..Write$GT$9write_str17h78fc1186f9ea9958E", ptr @_ZN4core3fmt5Write10write_char17h9e60ace3dc99d317E, ptr @_ZN4core3fmt5Write9write_fmt17h874f2e10001c9a4bE }>, align 8
@alloc_a439077caaee6bab9af745f1531d72a4 = private unnamed_addr constant <{ [86 x i8] }> <{ [86 x i8] c"a formatting trait implementation returned an error when the underlying stream did not" }>, align 1
@alloc_ed2c704fe2f96e342c92d47db71cec22 = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_a439077caaee6bab9af745f1531d72a4, [8 x i8] c"V\00\00\00\00\00\00\00" }>, align 8
@alloc_585d17e4973ca3fd2070b72bbcf25322 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_017b5920810a94c1d643e8c4bdb825f0, [16 x i8] c"I\00\00\00\00\00\00\00k\07\00\00\15\00\00\00" }>, align 8
@vtable.1 = private unnamed_addr constant <{ [24 x i8], ptr, ptr, ptr }> <{ [24 x i8] c"\00\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN4core3ops8function6FnOnce40call_once$u7b$$u7b$vtable.shim$u7d$$u7d$17h13fb699842d95547E", ptr @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17h08e8682a1011dfa5E", ptr @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17h08e8682a1011dfa5E" }>, align 8
@alloc_f9f166c613c4a169467ffca23608d95b = private unnamed_addr constant <{ [77 x i8] }> <{ [77 x i8] c"/rustc/05f9846f893b09a1be1fc8560e33fc3c815cfecb/library/std/src/thread/mod.rs" }>, align 1
@alloc_a2b897730724c361f3cae27fde9174d6 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f9f166c613c4a169467ffca23608d95b, [16 x i8] c"M\00\00\00\00\00\00\00\CE\06\00\00(\00\00\00" }>, align 8
@alloc_30d15bd89f44399433e3027fc9898e79 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f9f166c613c4a169467ffca23608d95b, [16 x i8] c"M\00\00\00\00\00\00\00\CE\06\00\00I\00\00\00" }>, align 8
@alloc_e3605bf48dd8479a638909176cc37fce = private unnamed_addr constant <{ [22 x i8] }> <{ [22 x i8] c"failed to spawn thread" }>, align 1
@alloc_0670f3f8b9d77c864eeff909d1e24d48 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f9f166c613c4a169467ffca23608d95b, [16 x i8] c"M\00\00\00\00\00\00\00\D9\02\00\00\1D\00\00\00" }>, align 8
@vtable.2 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @"_ZN4core3ptr148drop_in_place$LT$std..thread..Builder..spawn_unchecked_$LT$thread..main..$u7b$$u7b$closure$u7d$$u7d$$C$$LP$$RP$$GT$..$u7b$$u7b$closure$u7d$$u7d$$GT$17h1ecf5e9cb75a3b89E", [16 x i8] c"0\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN4core3ops8function6FnOnce40call_once$u7b$$u7b$vtable.shim$u7d$$u7d$17hb979d526f98512c9E" }>, align 8
@"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$3MIN17hfdf524cc8655dde6E" = external global %"core::sync::atomic::AtomicUsize"
@alloc_7a0078e56453c84a4274ce689b2bb39a = private unnamed_addr constant <{ [14 x i8] }> <{ [14 x i8] c"RUST_MIN_STACK" }>, align 1
@alloc_2ab079c8e2d597e54114ea81b69c3724 = private unnamed_addr constant <{ [53 x i8] }> <{ [53 x i8] c"fatal runtime error: something here is badly broken!\0A" }>, align 1
@alloc_8f2b267b2da59f0ca40e685edf28fc06 = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_2ab079c8e2d597e54114ea81b69c3724, [8 x i8] c"5\00\00\00\00\00\00\00" }>, align 8
@alloc_20b3d155afd5c58c42e598b7e6d186ef = private unnamed_addr constant <{ [93 x i8] }> <{ [93 x i8] c"unsafe precondition(s) violated: NonNull::new_unchecked requires that the pointer is non-null" }>, align 1
@alloc_1eb6f53a157dccb32488e066ad957e6d = private unnamed_addr constant <{ [82 x i8] }> <{ [82 x i8] c"unsafe precondition(s) violated: hint::unreachable_unchecked must never be reached" }>, align 1
@alloc_9cd20c3e415f4d39f0ceb012cb758628 = private unnamed_addr constant <{ [40 x i8] }> <{ [40 x i8] c"there is no such thing as a release load" }>, align 1
@alloc_b55f69a00b865c3d8c5f6dad0122f5bd = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_9cd20c3e415f4d39f0ceb012cb758628, [8 x i8] c"(\00\00\00\00\00\00\00" }>, align 8
@alloc_9b3598353cdee83e9f4e40b4ca9c05e1 = private unnamed_addr constant <{ [79 x i8] }> <{ [79 x i8] c"/rustc/05f9846f893b09a1be1fc8560e33fc3c815cfecb/library/core/src/sync/atomic.rs" }>, align 1
@alloc_2e5165e798a1ab65e89eceade35624b4 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_9b3598353cdee83e9f4e40b4ca9c05e1, [16 x i8] c"O\00\00\00\00\00\00\00\96\0E\00\00\18\00\00\00" }>, align 8
@alloc_96ab912d0054b46da785b206a96c9a45 = private unnamed_addr constant <{ [49 x i8] }> <{ [49 x i8] c"there is no such thing as an acquire-release load" }>, align 1
@alloc_0175cc81e1f5c8f5b757d44420d81e68 = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_96ab912d0054b46da785b206a96c9a45, [8 x i8] c"1\00\00\00\00\00\00\00" }>, align 8
@alloc_0505b1abde04e3b99b7be173592321e8 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_9b3598353cdee83e9f4e40b4ca9c05e1, [16 x i8] c"O\00\00\00\00\00\00\00\97\0E\00\00\17\00\00\00" }>, align 8
@alloc_bf39103a6db665396aab4632362d9353 = private unnamed_addr constant <{ [42 x i8] }> <{ [42 x i8] c"there is no such thing as an acquire store" }>, align 1
@alloc_d30e09dd75f4c40be0845475870856e6 = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_bf39103a6db665396aab4632362d9353, [8 x i8] c"*\00\00\00\00\00\00\00" }>, align 8
@alloc_0c2cffb487da26716c43c70e3233f1f5 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_9b3598353cdee83e9f4e40b4ca9c05e1, [16 x i8] c"O\00\00\00\00\00\00\00\87\0E\00\00\18\00\00\00" }>, align 8
@alloc_00c0bce0fa6327f8ec8e69d6d765d508 = private unnamed_addr constant <{ [50 x i8] }> <{ [50 x i8] c"there is no such thing as an acquire-release store" }>, align 1
@alloc_9b1e61e0572571d4b583b134cc9efd32 = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_00c0bce0fa6327f8ec8e69d6d765d508, [8 x i8] c"2\00\00\00\00\00\00\00" }>, align 8
@alloc_c500b24528a8c92aea747a8b80be70a1 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_9b3598353cdee83e9f4e40b4ca9c05e1, [16 x i8] c"O\00\00\00\00\00\00\00\88\0E\00\00\17\00\00\00" }>, align 8
@alloc_cd1513ae8d1ae22acf9342b8dfa1561d = private unnamed_addr constant <{ [164 x i8] }> <{ [164 x i8] c"unsafe precondition(s) violated: Layout::from_size_align_unchecked requires that align is a power of 2 and the rounded-up allocation size does not exceed isize::MAX" }>, align 1
@alloc_11195730e5236cfdc15ea13be1c301f9 = private unnamed_addr constant <{ [162 x i8] }> <{ [162 x i8] c"unsafe precondition(s) violated: slice::from_raw_parts requires the pointer to be aligned and non-null, and the total size of the slice not to exceed `isize::MAX`" }>, align 1
@alloc_d685bb4d9a1abf4f5af46d1af0d9ef8a = private unnamed_addr constant <{ [166 x i8] }> <{ [166 x i8] c"unsafe precondition(s) violated: slice::from_raw_parts_mut requires the pointer to be aligned and non-null, and the total size of the slice not to exceed `isize::MAX`" }>, align 1
@vtable.3 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @"_ZN4core3ptr42drop_in_place$LT$std..io..error..Error$GT$17hd3f18b1bbbd02253E", [16 x i8] c"\08\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN58_$LT$std..io..error..Error$u20$as$u20$core..fmt..Debug$GT$3fmt17hc13b853b31805fe6E" }>, align 8
@vtable.4 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @"_ZN4core3ptr91drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$17h0f56da129201f3ceE", [16 x i8] c"\10\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN67_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..fmt..Debug$GT$3fmt17h58c385125ddd0a07E" }>, align 8
@alloc_00ae4b301f7fab8ac9617c03fcbd7274 = private unnamed_addr constant <{ [43 x i8] }> <{ [43 x i8] c"called `Result::unwrap()` on an `Err` value" }>, align 1
@__rust_no_alloc_shim_is_unstable = external global i8
@alloc_3b99cf3889855522042186bfbc89cd01 = private unnamed_addr constant <{ [52 x i8] }> <{ [52 x i8] c"fatal runtime error: thread result panicked on drop\0A" }>, align 1
@alloc_c0e3aec3f6743dc4f8f81f1ffbf7918f = private unnamed_addr constant <{ ptr, [8 x i8] }> <{ ptr @alloc_3b99cf3889855522042186bfbc89cd01, [8 x i8] c"4\00\00\00\00\00\00\00" }>, align 8
@alloc_3fe746f277fd724e9b1ae0b294da0c3e = private unnamed_addr constant <{ [9 x i8] }> <{ [9 x i8] c"thread.rs" }>, align 1
@alloc_58d57e4a7b7614a749905c0ec18523da = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_3fe746f277fd724e9b1ae0b294da0c3e, [16 x i8] c"\09\00\00\00\00\00\00\00\05\00\00\00\0F\00\00\00" }>, align 8

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN106_$LT$core..ops..range..Range$LT$usize$GT$$u20$as$u20$core..slice..index..SliceIndex$LT$$u5b$T$u5d$$GT$$GT$13get_unchecked18precondition_check17h7f8253e4aea3a0d3E"(i64 %start1, i64 %end, i64 %len) unnamed_addr #0 {
start:
  %_4.not = icmp ult i64 %end, %start1
  %_5.not = icmp ugt i64 %end, %len
  %or.cond = select i1 %_4.not, i1 true, i1 %_5.not
  br i1 %or.cond, label %bb3, label %bb2

bb3:                                              ; preds = %start
  tail call void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr nonnull align 1 @alloc_fa017189c529f9a37ad81f1b7f28d734, i64 97) #24
  unreachable

bb2:                                              ; preds = %start
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc { ptr, i64 } @"_ZN110_$LT$core..ops..range..RangeFrom$LT$usize$GT$$u20$as$u20$core..slice..index..SliceIndex$LT$$u5b$T$u5d$$GT$$GT$5index17h392107c441cc72a6E"(i64 %self, ptr align 1 %slice.0, i64 %slice.1, ptr nocapture readnone align 8 %0) unnamed_addr #1 {
start:
  %_3 = icmp ugt i64 %self, %slice.1
  br i1 %_3, label %bb1, label %bb4

bb1:                                              ; preds = %start
  tail call void @_ZN4core5slice5index26slice_start_index_len_fail17hff7a9cb2afd02ea3E(i64 %self, i64 %slice.1, ptr nonnull align 8 @alloc_00571b400811b4c8c48fdddc5f7b06fa) #25
  unreachable

bb4:                                              ; preds = %start
  tail call fastcc void @"_ZN106_$LT$core..ops..range..Range$LT$usize$GT$$u20$as$u20$core..slice..index..SliceIndex$LT$$u5b$T$u5d$$GT$$GT$13get_unchecked18precondition_check17h7f8253e4aea3a0d3E"(i64 %self, i64 %slice.1, i64 %slice.1) #26
  %new_len = sub nuw i64 %slice.1, %self
  %_12 = getelementptr inbounds i8, ptr %slice.0, i64 %self
  %1 = insertvalue { ptr, i64 } poison, ptr %_12, 0
  %2 = insertvalue { ptr, i64 } %1, i64 %new_len, 1
  ret { ptr, i64 } %2
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN115_$LT$core..panic..unwind_safe..AssertUnwindSafe$LT$F$GT$$u20$as$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$GT$9call_once17h4b20e9d8f17a7a63E"(ptr nocapture readonly align 8 %self) unnamed_addr #1 {
start:
  %_3 = alloca [32 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %_3, ptr noundef nonnull align 8 dereferenceable(32) %self, i64 32, i1 false)
  call fastcc void @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$17h9779da2d25f6f67eE"(ptr nonnull align 8 %_3)
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN115_$LT$core..panic..unwind_safe..AssertUnwindSafe$LT$F$GT$$u20$as$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$GT$9call_once17hf6d2c2a784825dcfE"(ptr align 8 %self) unnamed_addr #1 {
start:
  tail call fastcc void @_ZN4core3ops8function6FnOnce9call_once17h745e4844eb065469E(ptr align 8 %self)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc ptr @_ZN3std2io5Write9write_all17h0c967dff4aa58e63E(ptr align 1 %self, ptr align 1 %0, i64 %1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_4 = alloca [16 x i8], align 8
  %2 = icmp eq i64 %1, 0
  br i1 %2, label %bb14, label %bb3

bb3:                                              ; preds = %bb16, %start
  %self.18 = phi i64 [ %self.1, %bb16 ], [ %1, %start ]
  %self.01 = phi ptr [ %_5.06, %bb16 ], [ %0, %start ]
  %3 = call { i64, ptr } @"_ZN69_$LT$std..sys..pal..unix..stdio..Stderr$u20$as$u20$std..io..Write$GT$5write17hb57121c90ff8fb05E"(ptr align 1 %self, ptr align 1 %self.01, i64 %self.18)
  %4 = extractvalue { i64, ptr } %3, 0
  %5 = extractvalue { i64, ptr } %3, 1
  store i64 %4, ptr %_4, align 8
  %6 = getelementptr inbounds i8, ptr %_4, i64 8
  store ptr %5, ptr %6, align 8
  %7 = icmp eq i64 %4, 0
  %8 = ptrtoint ptr %5 to i64
  br i1 %7, label %bb6, label %bb7

bb14:                                             ; preds = %bb16, %bb12, %bb6, %start
  %storemerge5 = phi ptr [ null, %bb16 ], [ null, %start ], [ %e3, %bb12 ], [ @alloc_0c6bd0c1dc63d8d7fb1eb0c800f5dec2, %bb6 ]
  ret ptr %storemerge5

bb6:                                              ; preds = %bb3
  %9 = icmp eq ptr %5, null
  br i1 %9, label %bb14, label %bb8

bb7:                                              ; preds = %bb3
  %_13 = invoke fastcc zeroext i1 @_ZN3std2io5error5Error14is_interrupted17h0e5b1219752bfee5E(ptr nonnull align 8 %6)
          to label %bb10 unwind label %bb20

bb8:                                              ; preds = %bb6
  %10 = invoke fastcc { ptr, i64 } @"_ZN110_$LT$core..ops..range..RangeFrom$LT$usize$GT$$u20$as$u20$core..slice..index..SliceIndex$LT$$u5b$T$u5d$$GT$$GT$5index17h392107c441cc72a6E"(i64 %8, ptr align 1 %self.01, i64 %self.18, ptr nonnull align 8 @alloc_00571b400811b4c8c48fdddc5f7b06fa)
          to label %bb21 unwind label %bb20

bb20:                                             ; preds = %bb8, %bb7
  %11 = landingpad { ptr, i32 }
          cleanup
  %_16 = load i64, ptr %_4, align 8
  %12 = icmp eq i64 %_16, 1
  br i1 %12, label %bb19, label %bb15

bb21:                                             ; preds = %bb8
  %_8.0 = extractvalue { ptr, i64 } %10, 0
  %_8.1 = extractvalue { ptr, i64 } %10, 1
  br label %bb18

bb18:                                             ; preds = %bb10, %bb21
  %self.1 = phi i64 [ %self.18, %bb10 ], [ %_8.1, %bb21 ]
  %_5.06 = phi ptr [ %self.01, %bb10 ], [ %_8.0, %bb21 ]
  %_15 = load i64, ptr %_4, align 8
  %13 = icmp eq i64 %_15, 1
  br i1 %13, label %bb17, label %bb16

bb10:                                             ; preds = %bb7
  br i1 %_13, label %bb18, label %bb12

bb12:                                             ; preds = %bb10
  %e3 = load ptr, ptr %6, align 8
  br label %bb14

bb17:                                             ; preds = %bb18
  call void @"_ZN4core3ptr42drop_in_place$LT$std..io..error..Error$GT$17hd3f18b1bbbd02253E"(ptr nonnull align 8 %6)
  br label %bb16

bb16:                                             ; preds = %bb17, %bb18
  %14 = icmp eq i64 %self.1, 0
  br i1 %14, label %bb14, label %bb3

bb19:                                             ; preds = %bb20
  invoke void @"_ZN4core3ptr42drop_in_place$LT$std..io..error..Error$GT$17hd3f18b1bbbd02253E"(ptr nonnull align 8 %6) #27
          to label %bb15 unwind label %terminate

bb15:                                             ; preds = %bb19, %bb20
  resume { ptr, i32 } %11

terminate:                                        ; preds = %bb19
  %15 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable
}

; Function Attrs: nonlazybind uwtable
define internal fastcc ptr @_ZN3std2io5Write9write_fmt17heb8534a9107a4aeaE(ptr align 1 %self, ptr align 8 %fmt) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_11 = alloca [48 x i8], align 8
  %output = alloca [16 x i8], align 8
  store ptr %self, ptr %output, align 8
  %0 = getelementptr inbounds i8, ptr %output, i64 8
  store ptr null, ptr %0, align 8
  %1 = invoke zeroext i1 @_ZN4core3fmt5write17h5af61a909e3ec64dE(ptr nonnull align 1 %output, ptr nonnull align 8 @vtable.0, ptr align 8 %fmt)
          to label %bb1 unwind label %bb7

bb7:                                              ; preds = %bb6, %start
  %2 = landingpad { ptr, i32 }
          cleanup
  invoke void @"_ZN4core3ptr97drop_in_place$LT$std..io..Write..write_fmt..Adapter$LT$std..sys..pal..unix..stdio..Stderr$GT$$GT$17h3feb79a655d2cd34E"(ptr nonnull align 8 %output) #27
          to label %bb8 unwind label %terminate

bb1:                                              ; preds = %start
  br i1 %1, label %bb3, label %bb4

bb4:                                              ; preds = %bb1
  call fastcc void @"_ZN4core3ptr81drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..io..error..Error$GT$$GT$17h2b54edf66f866416E"(ptr nonnull align 8 %0)
  br label %bb9

bb3:                                              ; preds = %bb1
  %3 = load ptr, ptr %0, align 8
  %.not = icmp eq ptr %3, null
  br i1 %.not, label %bb6, label %bb5

bb9:                                              ; preds = %bb5, %bb4
  %4 = phi ptr [ %3, %bb5 ], [ null, %bb4 ]
  ret ptr %4

bb6:                                              ; preds = %bb3
  store ptr @alloc_ed2c704fe2f96e342c92d47db71cec22, ptr %_11, align 8
  %5 = getelementptr inbounds i8, ptr %_11, i64 8
  store i64 1, ptr %5, align 8
  %6 = getelementptr inbounds i8, ptr %_11, i64 32
  store ptr null, ptr %6, align 8
  %7 = getelementptr inbounds i8, ptr %_11, i64 16
  store ptr inttoptr (i64 8 to ptr), ptr %7, align 8
  %8 = getelementptr inbounds i8, ptr %_11, i64 24
  store i64 0, ptr %8, align 8
  invoke void @_ZN4core9panicking9panic_fmt17h5764ee7030b7a73dE(ptr nonnull align 8 %_11, ptr nonnull align 8 @alloc_585d17e4973ca3fd2070b72bbcf25322) #25
          to label %unreachable unwind label %bb7

bb5:                                              ; preds = %bb3
  br label %bb9

unreachable:                                      ; preds = %bb6
  unreachable

terminate:                                        ; preds = %bb7
  %9 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb8:                                              ; preds = %bb7
  resume { ptr, i32 } %2
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @_ZN3std2io5error14repr_bitpacked11decode_repr17h16c11e3bb5e4aa29E(ptr nocapture writeonly sret([16 x i8]) align 8 %_0, ptr %ptr) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = ptrtoint ptr %ptr to i64
  %_5 = and i64 %0, 3
  switch i64 %_5, label %start.unreachabledefault [
    i64 2, label %bb5
    i64 3, label %bb4
    i64 0, label %bb3
    i64 1, label %bb2
  ]

start.unreachabledefault:                         ; preds = %start
  unreachable

bb5:                                              ; preds = %start
  %1 = lshr i64 %0, 32
  %code = trunc i64 %1 to i32
  %2 = getelementptr inbounds i8, ptr %_0, i64 4
  store i32 %code, ptr %2, align 4
  store i8 0, ptr %_0, align 8
  br label %bb8

bb4:                                              ; preds = %start
  %_10 = lshr i64 %0, 32
  %kind_bits = trunc i64 %_10 to i32
  %3 = call fastcc i8 @_ZN3std2io5error14repr_bitpacked14kind_from_prim17ha33e89224635e8f6E(i32 %kind_bits)
  br label %bb6

bb3:                                              ; preds = %start
  %4 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %ptr, ptr %4, align 8
  store i8 2, ptr %_0, align 8
  br label %bb8

bb2:                                              ; preds = %start
  %5 = getelementptr i8, ptr %ptr, i64 -1
  %_17 = call fastcc align 8 ptr @"_ZN78_$LT$std..io..error..repr_bitpacked..Repr$u20$as$u20$core..ops..drop..Drop$GT$4drop28_$u7b$$u7b$closure$u7d$$u7d$17h298baa15050563e1E"(ptr %5)
  br label %bb7

bb6:                                              ; preds = %bb4
  %6 = icmp eq i8 %3, 42
  br i1 %6, label %bb13, label %bb15

bb15:                                             ; preds = %bb6
  %7 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 %3, ptr %7, align 1
  store i8 1, ptr %_0, align 8
  br label %bb8

bb13:                                             ; preds = %bb6
  tail call fastcc void @_ZN4core4hint21unreachable_unchecked18precondition_check17h3cb274b1f380a508E() #26
  unreachable

bb8:                                              ; preds = %bb7, %bb15, %bb3, %bb5
  ret void

bb7:                                              ; preds = %bb2
  %8 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %5, ptr %8, align 8
  store i8 3, ptr %_0, align 8
  br label %bb8
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @_ZN3std2io5error14repr_bitpacked11decode_repr17hc8d18d3dfeb15337E(ptr nocapture writeonly sret([16 x i8]) align 8 %_0, ptr %ptr) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = ptrtoint ptr %ptr to i64
  %_5 = and i64 %0, 3
  switch i64 %_5, label %start.unreachabledefault [
    i64 2, label %bb5
    i64 3, label %bb4
    i64 0, label %bb3
    i64 1, label %bb2
  ]

start.unreachabledefault:                         ; preds = %start
  unreachable

bb5:                                              ; preds = %start
  %1 = lshr i64 %0, 32
  %code = trunc i64 %1 to i32
  %2 = getelementptr inbounds i8, ptr %_0, i64 4
  store i32 %code, ptr %2, align 4
  store i8 0, ptr %_0, align 8
  br label %bb8

bb4:                                              ; preds = %start
  %_10 = lshr i64 %0, 32
  %kind_bits = trunc i64 %_10 to i32
  %3 = call fastcc i8 @_ZN3std2io5error14repr_bitpacked14kind_from_prim17ha33e89224635e8f6E(i32 %kind_bits)
  br label %bb6

bb3:                                              ; preds = %start
  %4 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %ptr, ptr %4, align 8
  store i8 2, ptr %_0, align 8
  br label %bb8

bb2:                                              ; preds = %start
  %5 = getelementptr i8, ptr %ptr, i64 -1
  br label %bb7

bb6:                                              ; preds = %bb4
  %6 = icmp eq i8 %3, 42
  br i1 %6, label %bb13, label %bb15

bb15:                                             ; preds = %bb6
  %7 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 %3, ptr %7, align 1
  store i8 1, ptr %_0, align 8
  br label %bb8

bb13:                                             ; preds = %bb6
  tail call fastcc void @_ZN4core4hint21unreachable_unchecked18precondition_check17h3cb274b1f380a508E() #26
  unreachable

bb8:                                              ; preds = %bb7, %bb15, %bb3, %bb5
  ret void

bb7:                                              ; preds = %bb2
  %8 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %5, ptr %8, align 8
  store i8 3, ptr %_0, align 8
  br label %bb8
}

; Function Attrs: inlinehint mustprogress nofree norecurse nosync nounwind nonlazybind willreturn memory(none) uwtable
define internal fastcc i8 @_ZN3std2io5error14repr_bitpacked14kind_from_prim17ha33e89224635e8f6E(i32 %0) unnamed_addr #3 {
start:
  switch i32 %0, label %bb84 [
    i32 0, label %bb1
    i32 1, label %bb3
    i32 2, label %bb5
    i32 3, label %bb7
    i32 4, label %bb9
    i32 5, label %bb11
    i32 6, label %bb13
    i32 7, label %bb15
    i32 8, label %bb17
    i32 9, label %bb19
    i32 10, label %bb21
    i32 11, label %bb23
    i32 12, label %bb25
    i32 13, label %bb27
    i32 14, label %bb29
    i32 15, label %bb31
    i32 16, label %bb33
    i32 17, label %bb35
    i32 18, label %bb37
    i32 19, label %bb39
    i32 20, label %bb41
    i32 21, label %bb43
    i32 22, label %bb45
    i32 23, label %bb47
    i32 24, label %bb49
    i32 25, label %bb51
    i32 26, label %bb53
    i32 27, label %bb55
    i32 28, label %bb57
    i32 29, label %bb59
    i32 30, label %bb61
    i32 31, label %bb63
    i32 32, label %bb65
    i32 33, label %bb67
    i32 34, label %bb69
    i32 35, label %bb71
    i32 40, label %bb73
    i32 37, label %bb75
    i32 36, label %bb77
    i32 38, label %bb79
    i32 39, label %bb81
    i32 41, label %bb83
  ]

bb1:                                              ; preds = %start
  br label %bb85

bb85:                                             ; preds = %bb84, %bb83, %bb81, %bb79, %bb77, %bb75, %bb73, %bb71, %bb69, %bb67, %bb65, %bb63, %bb61, %bb59, %bb57, %bb55, %bb53, %bb51, %bb49, %bb47, %bb45, %bb43, %bb41, %bb39, %bb37, %bb35, %bb33, %bb31, %bb29, %bb27, %bb25, %bb23, %bb21, %bb19, %bb17, %bb15, %bb13, %bb11, %bb9, %bb7, %bb5, %bb3, %bb1
  %1 = phi i8 [ 42, %bb84 ], [ 41, %bb83 ], [ 39, %bb81 ], [ 38, %bb79 ], [ 36, %bb77 ], [ 37, %bb75 ], [ 40, %bb73 ], [ 35, %bb71 ], [ 34, %bb69 ], [ 33, %bb67 ], [ 32, %bb65 ], [ 31, %bb63 ], [ 30, %bb61 ], [ 29, %bb59 ], [ 28, %bb57 ], [ 27, %bb55 ], [ 26, %bb53 ], [ 25, %bb51 ], [ 24, %bb49 ], [ 23, %bb47 ], [ 22, %bb45 ], [ 21, %bb43 ], [ 20, %bb41 ], [ 19, %bb39 ], [ 18, %bb37 ], [ 17, %bb35 ], [ 16, %bb33 ], [ 15, %bb31 ], [ 14, %bb29 ], [ 13, %bb27 ], [ 12, %bb25 ], [ 11, %bb23 ], [ 10, %bb21 ], [ 9, %bb19 ], [ 8, %bb17 ], [ 7, %bb15 ], [ 6, %bb13 ], [ 5, %bb11 ], [ 4, %bb9 ], [ 3, %bb7 ], [ 2, %bb5 ], [ 1, %bb3 ], [ 0, %bb1 ]
  ret i8 %1

bb3:                                              ; preds = %start
  br label %bb85

bb5:                                              ; preds = %start
  br label %bb85

bb7:                                              ; preds = %start
  br label %bb85

bb9:                                              ; preds = %start
  br label %bb85

bb11:                                             ; preds = %start
  br label %bb85

bb13:                                             ; preds = %start
  br label %bb85

bb15:                                             ; preds = %start
  br label %bb85

bb17:                                             ; preds = %start
  br label %bb85

bb19:                                             ; preds = %start
  br label %bb85

bb21:                                             ; preds = %start
  br label %bb85

bb23:                                             ; preds = %start
  br label %bb85

bb25:                                             ; preds = %start
  br label %bb85

bb27:                                             ; preds = %start
  br label %bb85

bb29:                                             ; preds = %start
  br label %bb85

bb31:                                             ; preds = %start
  br label %bb85

bb33:                                             ; preds = %start
  br label %bb85

bb35:                                             ; preds = %start
  br label %bb85

bb37:                                             ; preds = %start
  br label %bb85

bb39:                                             ; preds = %start
  br label %bb85

bb41:                                             ; preds = %start
  br label %bb85

bb43:                                             ; preds = %start
  br label %bb85

bb45:                                             ; preds = %start
  br label %bb85

bb47:                                             ; preds = %start
  br label %bb85

bb49:                                             ; preds = %start
  br label %bb85

bb51:                                             ; preds = %start
  br label %bb85

bb53:                                             ; preds = %start
  br label %bb85

bb55:                                             ; preds = %start
  br label %bb85

bb57:                                             ; preds = %start
  br label %bb85

bb59:                                             ; preds = %start
  br label %bb85

bb61:                                             ; preds = %start
  br label %bb85

bb63:                                             ; preds = %start
  br label %bb85

bb65:                                             ; preds = %start
  br label %bb85

bb67:                                             ; preds = %start
  br label %bb85

bb69:                                             ; preds = %start
  br label %bb85

bb71:                                             ; preds = %start
  br label %bb85

bb73:                                             ; preds = %start
  br label %bb85

bb75:                                             ; preds = %start
  br label %bb85

bb77:                                             ; preds = %start
  br label %bb85

bb79:                                             ; preds = %start
  br label %bb85

bb81:                                             ; preds = %start
  br label %bb85

bb83:                                             ; preds = %start
  br label %bb85

bb84:                                             ; preds = %start
  br label %bb85
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc zeroext i1 @_ZN3std2io5error5Error14is_interrupted17h0e5b1219752bfee5E(ptr nocapture readonly align 8 %self) unnamed_addr #1 {
start:
  %_2 = alloca [16 x i8], align 8
  %_15 = load ptr, ptr %self, align 8
  call fastcc void @_ZN3std2io5error14repr_bitpacked11decode_repr17hc8d18d3dfeb15337E(ptr nonnull sret([16 x i8]) align 8 %_2, ptr %_15)
  %0 = load i8, ptr %_2, align 8
  switch i8 %0, label %bb1 [
    i8 0, label %bb5
    i8 1, label %bb3
    i8 2, label %bb2
    i8 3, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb5:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %_2, i64 4
  %code = load i32, ptr %1, align 4
  %2 = icmp eq i32 %code, 4
  br label %bb6

bb3:                                              ; preds = %start
  %3 = getelementptr inbounds i8, ptr %_2, i64 1
  %4 = load i8, ptr %3, align 1
  %5 = icmp eq i8 %4, 35
  br label %bb6

bb2:                                              ; preds = %start
  %6 = getelementptr inbounds i8, ptr %_2, i64 8
  %m = load ptr, ptr %6, align 8
  %7 = getelementptr inbounds i8, ptr %m, i64 16
  %8 = load i8, ptr %7, align 8
  %9 = icmp eq i8 %8, 35
  br label %bb6

bb4:                                              ; preds = %start
  %10 = getelementptr inbounds i8, ptr %_2, i64 8
  %c = load ptr, ptr %10, align 8
  %11 = getelementptr inbounds i8, ptr %c, i64 16
  %12 = load i8, ptr %11, align 8
  %13 = icmp eq i8 %12, 35
  br label %bb6

bb6:                                              ; preds = %bb4, %bb2, %bb3, %bb5
  %.in = phi i1 [ %13, %bb4 ], [ %9, %bb2 ], [ %5, %bb3 ], [ %2, %bb5 ]
  ret i1 %.in
}

; Function Attrs: nonlazybind uwtable
define hidden i64 @_ZN3std2rt10lang_start17h86bf9a2bb16d62ccE(ptr %main, i64 %argc, ptr %argv, i8 %sigpipe) unnamed_addr #2 {
start:
  %_7 = alloca [8 x i8], align 8
  store ptr %main, ptr %_7, align 8
  %_0 = call i64 @_ZN3std2rt19lang_start_internal17h15895544e2012228E(ptr nonnull align 1 %_7, ptr nonnull align 8 @vtable.1, i64 %argc, ptr %argv, i8 %sigpipe)
  ret i64 %_0
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal i32 @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17h08e8682a1011dfa5E"(ptr nocapture readonly align 8 %_1) unnamed_addr #1 {
start:
  %_4 = load ptr, ptr %_1, align 8
  tail call fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h818bdeeea838ecdaE(ptr %_4)
  ret i32 0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @_ZN3std3env6var_os17hd73a2e171448d5f9E(ptr sret([24 x i8]) align 8 %_0, ptr nocapture readnone align 1 %0, i64 %1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %key = alloca [16 x i8], align 8
  store ptr @alloc_7a0078e56453c84a4274ce689b2bb39a, ptr %key, align 8
  %2 = getelementptr inbounds i8, ptr %key, i64 8
  store i64 14, ptr %2, align 8
  %3 = call fastcc { ptr, i64 } @"_ZN55_$LT$$RF$T$u20$as$u20$core..convert..AsRef$LT$U$GT$$GT$6as_ref17h080c2bc2d1ed8ea5E"(ptr nonnull align 8 %key)
  br label %bb1

bb4:                                              ; preds = %bb1
  %4 = landingpad { ptr, i32 }
          cleanup
  resume { ptr, i32 } %4

bb1:                                              ; preds = %start
  %_2.0 = extractvalue { ptr, i64 } %3, 0
  %_2.1 = extractvalue { ptr, i64 } %3, 1
  invoke void @_ZN3std3env7_var_os17hdbaf84f7fd796c40E(ptr sret([24 x i8]) align 8 %_0, ptr align 1 %_2.0, i64 %_2.1)
          to label %bb2 unwind label %bb4

bb2:                                              ; preds = %bb1
  ret void
}

; Function Attrs: inlinehint mustprogress nofree norecurse nosync nounwind nonlazybind willreturn memory(none) uwtable
define internal fastcc { ptr, i64 } @"_ZN3std3ffi6os_str85_$LT$impl$u20$core..convert..AsRef$LT$std..ffi..os_str..OsStr$GT$$u20$for$u20$str$GT$6as_ref17h7933ef7b0ed900f8E"(ptr align 1 %self.0, i64 %self.1) unnamed_addr #3 {
start:
  %0 = insertvalue { ptr, i64 } poison, ptr %self.0, 0
  %1 = insertvalue { ptr, i64 } %0, i64 %self.1, 1
  ret { ptr, i64 } %1
}

; Function Attrs: noinline nonlazybind uwtable
define internal fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h1b284b508daf9e7dE() unnamed_addr #4 {
start:
  tail call void asm sideeffect "", "~{memory}"() #26, !srcloc !4
  ret void
}

; Function Attrs: noinline nonlazybind uwtable
define internal fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h3982050efbe7c645E(ptr nocapture readonly align 8 %f) unnamed_addr #4 {
start:
  tail call fastcc void @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$17hb86f4ca75b14e330E"(ptr align 8 %f)
  tail call void asm sideeffect "", "~{memory}"() #26, !srcloc !4
  ret void
}

; Function Attrs: noinline nonlazybind uwtable
define internal fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h818bdeeea838ecdaE(ptr nocapture readonly %f) unnamed_addr #4 {
start:
  tail call fastcc void @_ZN4core3ops8function6FnOnce9call_once17h56a157ba2e54c574E(ptr %f)
  tail call void asm sideeffect "", "~{memory}"() #26, !srcloc !4
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc { ptr, ptr } @"_ZN3std6thread18JoinInner$LT$T$GT$4join17he4ea4010d73023d8E"(ptr align 8 %self) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_15 = alloca [24 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 16
  %_3 = load i64, ptr %0, align 8
  invoke void @_ZN3std3sys3pal4unix6thread6Thread4join17h2c75ad475615760aE(i64 %_3)
          to label %bb1 unwind label %bb7

bb7:                                              ; preds = %bb12, %bb10, %bb1, %start
  %1 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %self) #27
          to label %bb6 unwind label %terminate

bb1:                                              ; preds = %start
  %this = getelementptr inbounds i8, ptr %self, i64 8
  %_10 = invoke fastcc zeroext i1 @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9is_unique17h89928c48f14e04d5E"(ptr nonnull align 8 %this)
          to label %bb8 unwind label %bb7

bb8:                                              ; preds = %bb1
  br i1 %_10, label %bb9, label %bb10

bb10:                                             ; preds = %bb8
  invoke void @_ZN4core6option13unwrap_failed17hb62b1ad0e5e99b27E(ptr nonnull align 8 @alloc_a2b897730724c361f3cae27fde9174d6) #25
          to label %unreachable unwind label %bb7

bb9:                                              ; preds = %bb8
  %_13 = load ptr, ptr %this, align 8
  store i64 0, ptr %_15, align 8
  %2 = getelementptr inbounds i8, ptr %_13, i64 24
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %self1, ptr noundef nonnull align 8 dereferenceable(24) %2, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %2, ptr noundef nonnull align 8 dereferenceable(24) %_15, i64 24, i1 false)
  %_16 = load i64, ptr %self1, align 8
  %3 = icmp eq i64 %_16, 0
  br i1 %3, label %bb12, label %bb13

unreachable:                                      ; preds = %bb12, %bb10
  unreachable

bb12:                                             ; preds = %bb9
  invoke void @_ZN4core6option13unwrap_failed17hb62b1ad0e5e99b27E(ptr nonnull align 8 @alloc_30d15bd89f44399433e3027fc9898e79) #25
          to label %unreachable unwind label %bb7

bb13:                                             ; preds = %bb9
  %4 = getelementptr inbounds i8, ptr %self1, i64 8
  %val.0 = load ptr, ptr %4, align 8
  %5 = getelementptr inbounds i8, ptr %self1, i64 16
  %val.1 = load ptr, ptr %5, align 8
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %self)
          to label %bb5 unwind label %bb4

bb4:                                              ; preds = %bb13
  %6 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %this) #27
          to label %bb2 unwind label %terminate

bb5:                                              ; preds = %bb13
  tail call fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %this)
  %7 = insertvalue { ptr, ptr } poison, ptr %val.0, 0
  %8 = insertvalue { ptr, ptr } %7, ptr %val.1, 1
  ret { ptr, ptr } %8

terminate:                                        ; preds = %bb6, %bb4, %bb7
  %9 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb2:                                              ; preds = %bb6, %bb4
  %.pn = phi { ptr, i32 } [ %1, %bb6 ], [ %6, %bb4 ]
  resume { ptr, i32 } %.pn

bb6:                                              ; preds = %bb7
  %10 = getelementptr inbounds i8, ptr %self, i64 8
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %10) #27
          to label %bb2 unwind label %terminate
}

; Function Attrs: nonlazybind uwtable
define internal fastcc { ptr, ptr } @"_ZN3std6thread19JoinHandle$LT$T$GT$4join17h53fd9b17ba01a95cE"(ptr nocapture readonly align 8 %self) unnamed_addr #2 {
start:
  %_2 = alloca [24 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_2, ptr noundef nonnull align 8 dereferenceable(24) %self, i64 24, i1 false)
  %0 = call fastcc { ptr, ptr } @"_ZN3std6thread18JoinInner$LT$T$GT$4join17he4ea4010d73023d8E"(ptr nonnull align 8 %_2)
  ret { ptr, ptr } %0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @_ZN3std6thread5spawn17h4be0159e72d5f250E(ptr nocapture writeonly sret([24 x i8]) align 8 %_0) unnamed_addr #2 {
start:
  %_4 = alloca [24 x i8], align 8
  %self = alloca [48 x i8], align 8
  %_2 = alloca [24 x i8], align 8
  store i64 -9223372036854775808, ptr %_4, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %0, ptr noundef nonnull align 8 dereferenceable(24) %_4, i64 24, i1 false)
  store i64 0, ptr %self, align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 40
  store i8 0, ptr %1, align 8
  call fastcc void @_ZN3std6thread7Builder15spawn_unchecked17he38b2999b4b2c7e5E(ptr nonnull sret([24 x i8]) align 8 %_2, ptr nonnull align 8 %self)
  call fastcc void @"_ZN4core6result19Result$LT$T$C$E$GT$6expect17h3b3e34a57d136dbfE"(ptr sret([24 x i8]) align 8 %_0, ptr nonnull align 8 %_2, ptr nonnull align 1 @alloc_e3605bf48dd8479a638909176cc37fce, i64 22, ptr nonnull align 8 @alloc_0670f3f8b9d77c864eeff909d1e24d48)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @_ZN3std6thread7Builder15spawn_unchecked17he38b2999b4b2c7e5E(ptr nocapture writeonly sret([24 x i8]) align 8 %_0, ptr nocapture readonly align 8 %self) unnamed_addr #2 {
start:
  %v = alloca [24 x i8], align 8
  %val = alloca [24 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %_4 = alloca [24 x i8], align 8
  %_3 = alloca [24 x i8], align 8
  call fastcc void @_ZN3std6thread7Builder16spawn_unchecked_17h05b3f43050a662f9E(ptr nonnull sret([24 x i8]) align 8 %self1, ptr align 8 %self, ptr null)
  %0 = load ptr, ptr %self1, align 8
  %.not = icmp eq ptr %0, null
  br i1 %.not, label %bb4, label %bb5

bb5:                                              ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %v, ptr noundef nonnull align 8 dereferenceable(24) %self1, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_4, ptr noundef nonnull align 8 dereferenceable(24) %v, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %val, ptr noundef nonnull align 8 dereferenceable(24) %_4, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_3, ptr noundef nonnull align 8 dereferenceable(24) %val, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_0, ptr noundef nonnull align 8 dereferenceable(24) %_3, i64 24, i1 false)
  br label %bb3

bb4:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %self1, i64 8
  %e = load ptr, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %_4, i64 8
  store ptr %e, ptr %2, align 8
  store ptr null, ptr %_4, align 8
  %3 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %e, ptr %3, align 8
  store ptr null, ptr %_0, align 8
  br label %bb3

bb3:                                              ; preds = %bb4, %bb5
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @_ZN3std6thread7Builder16spawn_unchecked_17h05b3f43050a662f9E(ptr nocapture writeonly sret([24 x i8]) align 8 %_0, ptr nocapture readonly align 8 %self, ptr nocapture readnone %0) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_68 = alloca [48 x i8], align 8
  %_51 = alloca [24 x i8], align 8
  %_34 = alloca [24 x i8], align 8
  %_31 = alloca [48 x i8], align 8
  %main = alloca [48 x i8], align 8
  %value = alloca [24 x i8], align 8
  %_18 = alloca [24 x i8], align 8
  %data = alloca [32 x i8], align 8
  %my_packet = alloca [8 x i8], align 8
  %their_thread = alloca [8 x i8], align 8
  %hooks = alloca [32 x i8], align 8
  %_10 = alloca [24 x i8], align 8
  %my_thread = alloca [8 x i8], align 8
  %name = alloca [24 x i8], align 8
  %scope_data = alloca [8 x i8], align 8
  store ptr null, ptr %scope_data, align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %name, ptr noundef nonnull align 8 dereferenceable(24) %1, i64 24, i1 false)
  %2 = load i64, ptr %self, align 8
  %3 = getelementptr inbounds i8, ptr %self, i64 8
  %4 = load i64, ptr %3, align 8
  %5 = getelementptr inbounds i8, ptr %self, i64 40
  %6 = load i8, ptr %5, align 8
  %7 = and i8 %6, 1
  %no_hooks.not = icmp eq i8 %7, 0
  %8 = icmp eq i64 %2, 0
  br i1 %8, label %bb31, label %bb30

bb31:                                             ; preds = %start
  %9 = invoke fastcc i64 @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$17h17987118a3c1e2a8E"()
          to label %bb30 unwind label %cleanup

bb27:                                             ; preds = %bb16, %cleanup
  %.pn.pn.pn.pn = phi { ptr, i32 } [ %.pn.pn.pn, %bb16 ], [ %14, %cleanup ]
  %10 = phi i8 [ %19, %bb16 ], [ 1, %cleanup ]
  %11 = phi i8 [ 0, %bb16 ], [ %13, %cleanup ]
  %12 = and i8 %11, 1
  %.not = icmp eq i8 %12, 0
  br i1 %.not, label %bb17, label %bb26

cleanup:                                          ; preds = %bb1, %bb30, %bb31
  %13 = phi i8 [ 0, %bb1 ], [ 1, %bb30 ], [ 1, %bb31 ]
  %14 = landingpad { ptr, i32 }
          cleanup
  br label %bb27

bb30:                                             ; preds = %bb31, %start
  %_37 = phi i64 [ %4, %start ], [ %9, %bb31 ]
  %id = invoke i64 @_ZN3std6thread8ThreadId3new17h7003da286394862eE()
          to label %bb1 unwind label %cleanup

bb1:                                              ; preds = %bb30
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_10, ptr noundef nonnull align 8 dereferenceable(24) %name, i64 24, i1 false)
  %15 = invoke ptr @_ZN3std6thread6Thread3new17hdbb763b882006a55E(i64 %id, ptr nonnull align 8 %_10)
          to label %bb2 unwind label %cleanup

bb2:                                              ; preds = %bb1
  store ptr %15, ptr %my_thread, align 8
  br i1 %no_hooks.not, label %bb3, label %bb33

bb3:                                              ; preds = %bb2
  invoke void @_ZN3std6thread9spawnhook15run_spawn_hooks17h37121d6070a20e5bE(ptr nonnull sret([32 x i8]) align 8 %hooks, ptr nonnull align 8 %my_thread)
          to label %bb3.bb5_crit_edge unwind label %cleanup3

bb3.bb5_crit_edge:                                ; preds = %bb3
  %_63.pre = load ptr, ptr %my_thread, align 8
  br label %bb5

bb33:                                             ; preds = %bb2
  store i64 0, ptr %_51, align 8
  %16 = getelementptr inbounds i8, ptr %_51, i64 8
  store ptr inttoptr (i64 8 to ptr), ptr %16, align 8
  %17 = getelementptr inbounds i8, ptr %_51, i64 16
  store i64 0, ptr %17, align 8
  %18 = getelementptr inbounds i8, ptr %hooks, i64 24
  store ptr null, ptr %18, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %hooks, ptr noundef nonnull align 8 dereferenceable(24) %_51, i64 24, i1 false)
  br label %bb5

bb16:                                             ; preds = %bb24, %bb25, %cleanup3
  %.pn.pn.pn = phi { ptr, i32 } [ %.pn.pn, %bb24 ], [ %.pn.pn, %bb25 ], [ %20, %cleanup3 ]
  %19 = phi i8 [ 0, %bb24 ], [ 0, %bb25 ], [ 1, %cleanup3 ]
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %my_thread) #27
          to label %bb27 unwind label %terminate

cleanup3:                                         ; preds = %bb3
  %20 = landingpad { ptr, i32 }
          cleanup
  br label %bb16

bb5:                                              ; preds = %bb33, %bb3.bb5_crit_edge
  %_63 = phi ptr [ %_63.pre, %bb3.bb5_crit_edge ], [ %15, %bb33 ]
  %21 = atomicrmw add ptr %_63, i64 1 monotonic, align 8
  %_58 = icmp slt i64 %21, 0
  br i1 %_58, label %bb34, label %bb35

bb35:                                             ; preds = %bb5
  %ptr = load ptr, ptr %my_thread, align 8
  store ptr %ptr, ptr %their_thread, align 8
  %_17 = load ptr, ptr %scope_data, align 8
  store i64 0, ptr %value, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_18, ptr noundef nonnull align 8 dereferenceable(24) %value, i64 24, i1 false)
  store ptr %_17, ptr %data, align 8
  %22 = getelementptr inbounds i8, ptr %data, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %22, ptr noundef nonnull align 8 dereferenceable(24) %_18, i64 24, i1 false)
  store i64 1, ptr %_68, align 8
  %23 = getelementptr inbounds i8, ptr %_68, i64 8
  store i64 1, ptr %23, align 8
  %24 = getelementptr inbounds i8, ptr %_68, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %24, ptr noundef nonnull align 8 dereferenceable(32) %data, i64 32, i1 false)
  %_4.i = invoke fastcc ptr @_ZN5alloc5alloc15exchange_malloc17ha62fdc569756284dE(i64 48, i64 8)
          to label %bb37 unwind label %cleanup.i

cleanup.i:                                        ; preds = %bb35
  %25 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr85drop_in_place$LT$alloc..sync..ArcInner$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h2bec30a02ae5674bE"(ptr nonnull align 8 %_68) #27
          to label %cleanup5.body unwind label %terminate.i

terminate.i:                                      ; preds = %cleanup.i
  %26 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb34:                                             ; preds = %bb5
  call void @llvm.trap()
  unreachable

bb23:                                             ; preds = %bb15, %cleanup5.body
  %.pn.pn = phi { ptr, i32 } [ %.pn, %bb15 ], [ %25, %cleanup5.body ]
  %.not3 = phi i1 [ true, %bb15 ], [ false, %cleanup5.body ]
  br i1 %.not3, label %bb25, label %bb22

cleanup5.body:                                    ; preds = %cleanup.i
  br label %bb23

bb37:                                             ; preds = %bb35
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(48) %_4.i, ptr noundef nonnull align 8 dereferenceable(48) %_68, i64 48, i1 false)
  store ptr %_4.i, ptr %my_packet, align 8
  %27 = atomicrmw add ptr %_4.i, i64 1 monotonic, align 8
  %_77 = icmp slt i64 %27, 0
  br i1 %_77, label %bb38, label %bb39

bb39:                                             ; preds = %bb37
  %ptr8 = load ptr, ptr %my_packet, align 8
  %28 = load ptr, ptr %their_thread, align 8
  %29 = getelementptr inbounds i8, ptr %main, i64 32
  store ptr %28, ptr %29, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %main, ptr noundef nonnull align 8 dereferenceable(32) %hooks, i64 32, i1 false)
  %30 = getelementptr inbounds i8, ptr %main, i64 40
  store ptr %ptr8, ptr %30, align 8
  %31 = getelementptr inbounds i8, ptr %ptr8, i64 16
  %32 = load ptr, ptr %31, align 8
  %.not5 = icmp eq ptr %32, null
  br i1 %.not5, label %bb7, label %bb6

bb38:                                             ; preds = %bb37
  call void @llvm.trap()
  unreachable

bb6:                                              ; preds = %bb39
  %_29 = getelementptr inbounds i8, ptr %32, i64 16
  invoke void @_ZN3std6thread6scoped9ScopeData29increment_num_running_threads17h09fed5621c7665b6E(ptr nonnull align 8 %_29)
          to label %bb7 unwind label %cleanup11

bb7:                                              ; preds = %bb6, %bb39
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(48) %_31, ptr noundef nonnull align 8 dereferenceable(48) %main, i64 48, i1 false)
  %_4.i16 = invoke fastcc ptr @_ZN5alloc5alloc15exchange_malloc17ha62fdc569756284dE(i64 48, i64 8)
          to label %bb43 unwind label %cleanup.i17

cleanup.i17:                                      ; preds = %bb7
  %33 = landingpad { ptr, i32 }
          cleanup
  invoke void @"_ZN4core3ptr148drop_in_place$LT$std..thread..Builder..spawn_unchecked_$LT$thread..main..$u7b$$u7b$closure$u7d$$u7d$$C$$LP$$RP$$GT$..$u7b$$u7b$closure$u7d$$u7d$$GT$17h1ecf5e9cb75a3b89E"(ptr nonnull align 8 %_31) #27
          to label %bb3.i19 unwind label %terminate.i18

terminate.i18:                                    ; preds = %cleanup.i17
  %34 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb3.i19:                                          ; preds = %cleanup.i17
  br label %bb21

bb21:                                             ; preds = %cleanup11, %bb3.i19
  %.pn = phi { ptr, i32 } [ %33, %bb3.i19 ], [ %38, %cleanup11 ]
  %35 = phi i8 [ 0, %bb3.i19 ], [ %37, %cleanup11 ]
  %36 = and i8 %35, 1
  %.not6 = icmp eq i8 %36, 0
  br i1 %.not6, label %bb15, label %bb20

cleanup11:                                        ; preds = %bb43, %bb6
  %37 = phi i8 [ 0, %bb43 ], [ 1, %bb6 ]
  %38 = landingpad { ptr, i32 }
          cleanup
  br label %bb21

bb43:                                             ; preds = %bb7
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(48) %_4.i16, ptr noundef nonnull align 8 dereferenceable(48) %_31, i64 48, i1 false)
  call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h897756ce3b35f415E"(ptr nonnull %_4.i16) #26
  %39 = invoke { i64, ptr } @_ZN3std3sys3pal4unix6thread6Thread3new17h14599304eded2348E(i64 %_37, ptr nonnull align 1 %_4.i16, ptr nonnull align 8 @vtable.2)
          to label %bb9 unwind label %cleanup11

bb9:                                              ; preds = %bb43
  %40 = extractvalue { i64, ptr } %39, 0
  %41 = extractvalue { i64, ptr } %39, 1
  %42 = icmp eq i64 %40, 0
  br i1 %42, label %bb45, label %bb44

bb45:                                             ; preds = %bb9
  %43 = ptrtoint ptr %41 to i64
  %_41 = load ptr, ptr %my_thread, align 8
  %44 = getelementptr inbounds i8, ptr %_34, i64 16
  store i64 %43, ptr %44, align 8
  store ptr %_41, ptr %_34, align 8
  %45 = getelementptr inbounds i8, ptr %_34, i64 8
  store ptr %ptr8, ptr %45, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_0, ptr noundef nonnull align 8 dereferenceable(24) %_34, i64 24, i1 false)
  br label %bb13

bb44:                                             ; preds = %bb9
  %46 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %41, ptr %46, align 8
  store ptr null, ptr %_0, align 8
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %my_packet)
          to label %bb11 unwind label %bb14

bb13:                                             ; preds = %bb11, %bb45
  ret void

bb14:                                             ; preds = %bb44
  %47 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %my_thread) #27
          to label %bb17 unwind label %terminate

bb11:                                             ; preds = %bb44
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %my_thread)
          to label %bb13 unwind label %cleanup15

bb17:                                             ; preds = %bb26, %cleanup15, %bb14, %bb27
  %.pn.pn.pn.pn.pn = phi { ptr, i32 } [ %.pn.pn.pn.pn, %bb26 ], [ %50, %cleanup15 ], [ %47, %bb14 ], [ %.pn.pn.pn.pn, %bb27 ]
  %48 = phi i8 [ %10, %bb26 ], [ 0, %cleanup15 ], [ 0, %bb14 ], [ %10, %bb27 ]
  %49 = and i8 %48, 1
  %.not1 = icmp eq i8 %49, 0
  br i1 %.not1, label %bb19, label %bb28

cleanup15:                                        ; preds = %bb11
  %50 = landingpad { ptr, i32 }
          cleanup
  br label %bb17

terminate:                                        ; preds = %bb28, %bb26, %bb24, %bb22, %bb20, %bb15, %bb14, %bb16
  %51 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb15:                                             ; preds = %bb20, %bb21
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %my_packet) #27
          to label %bb23 unwind label %terminate

bb20:                                             ; preds = %bb21
  invoke void @"_ZN4core3ptr148drop_in_place$LT$std..thread..Builder..spawn_unchecked_$LT$thread..main..$u7b$$u7b$closure$u7d$$u7d$$C$$LP$$RP$$GT$..$u7b$$u7b$closure$u7d$$u7d$$GT$17h1ecf5e9cb75a3b89E"(ptr nonnull align 8 %main) #27
          to label %bb15 unwind label %terminate

bb25:                                             ; preds = %bb22, %bb23
  br i1 %.not3, label %bb16, label %bb24

bb22:                                             ; preds = %bb23
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %their_thread) #27
          to label %bb25 unwind label %terminate

bb24:                                             ; preds = %bb25
  invoke fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..thread..spawnhook..ChildSpawnHooks$GT$17h039b0efcd36dfe7cE"(ptr nonnull align 8 %hooks) #27
          to label %bb16 unwind label %terminate

bb26:                                             ; preds = %bb27
  invoke fastcc void @"_ZN4core3ptr70drop_in_place$LT$core..option..Option$LT$alloc..string..String$GT$$GT$17h630b414a4a417652E"(ptr nonnull align 8 %name) #27
          to label %bb17 unwind label %terminate

bb28:                                             ; preds = %bb17
  invoke fastcc void @"_ZN4core3ptr103drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..scoped..ScopeData$GT$$GT$$GT$17hc0ac9c13480a5c6dE"(ptr nonnull align 8 %scope_data) #27
          to label %bb19 unwind label %terminate

bb19:                                             ; preds = %bb28, %bb17
  resume { ptr, i32 } %.pn.pn.pn.pn.pn
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc i64 @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$17h17987118a3c1e2a8E"() unnamed_addr #1 {
start:
  %_14 = alloca [24 x i8], align 8
  %x = alloca [24 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %n = tail call fastcc i64 @_ZN4core4sync6atomic11atomic_load17hfe4f0bc4fe7882afE(ptr nonnull @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$3MIN17hfdf524cc8655dde6E", i8 0)
  %0 = icmp eq i64 %n, 0
  br i1 %0, label %bb2, label %bb1

bb2:                                              ; preds = %start
  call fastcc void @_ZN3std3env6var_os17hd73a2e171448d5f9E(ptr nonnull sret([24 x i8]) align 8 %self1, ptr nonnull align 1 @alloc_7a0078e56453c84a4274ce689b2bb39a, i64 14)
  %1 = load i64, ptr %self1, align 8
  %2 = icmp eq i64 %1, -9223372036854775808
  br i1 %2, label %bb10, label %bb8

bb1:                                              ; preds = %start
  %3 = add i64 %n, -1
  br label %bb4

bb8:                                              ; preds = %bb2
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %x, ptr noundef nonnull align 8 dereferenceable(24) %self1, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_14, ptr noundef nonnull align 8 dereferenceable(24) %x, i64 24, i1 false)
  %4 = call fastcc { i64, i64 } @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$17h10f437664f23c603E"(ptr nonnull align 8 %_14)
  %5 = extractvalue { i64, i64 } %4, 0
  %6 = icmp eq i64 %5, 0
  %7 = extractvalue { i64, i64 } %4, 1
  %spec.select = select i1 %6, i64 2097152, i64 %7
  br label %bb10

bb10:                                             ; preds = %bb8, %bb2
  %storemerge1 = phi i64 [ 2097152, %bb2 ], [ %spec.select, %bb8 ]
  %val = add i64 %storemerge1, 1
  call fastcc void @_ZN4core4sync6atomic12atomic_store17hfd39a06dd645a480E(ptr nonnull @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$3MIN17hfdf524cc8655dde6E", i64 %val, i8 0)
  br label %bb4

bb4:                                              ; preds = %bb10, %bb1
  %storemerge = phi i64 [ %3, %bb1 ], [ %storemerge1, %bb10 ]
  ret i64 %storemerge
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$17hab62b46161983737E"(ptr align 8 %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %_12 = alloca [0 x i8], align 8
  %_57 = alloca [32 x i8], align 8
  %data = alloca [32 x i8], align 8
  %_x = alloca [8 x i8], align 8
  %_24 = alloca [24 x i8], align 8
  %_23 = alloca [32 x i8], align 8
  %f = alloca [32 x i8], align 8
  %_10 = alloca [48 x i8], align 8
  %_8 = alloca [8 x i8], align 8
  %_thread = alloca [8 x i8], align 8
  %_2 = alloca [8 x i8], align 8
  %0 = getelementptr inbounds i8, ptr %_1, i64 32
  %_44 = load ptr, ptr %0, align 8
  %1 = atomicrmw add ptr %_44, i64 1 monotonic, align 8
  %_39 = icmp slt i64 %1, 0
  br i1 %_39, label %bb22, label %bb23

bb23:                                             ; preds = %start
  %ptr = load ptr, ptr %0, align 8
  %2 = invoke ptr @_ZN3std6thread7current11set_current17h8271487b37713e2cE(ptr %ptr)
          to label %bb1 unwind label %cleanup

bb22:                                             ; preds = %start
  tail call void @llvm.trap()
  unreachable

bb21:                                             ; preds = %bb11, %bb12, %cleanup
  %.pn = phi { ptr, i32 } [ %23, %bb11 ], [ %12, %bb12 ], [ %6, %cleanup ]
  %3 = phi i8 [ 1, %bb11 ], [ 1, %bb12 ], [ %5, %cleanup ]
  %4 = phi i8 [ 0, %bb11 ], [ 1, %bb12 ], [ %5, %cleanup ]
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %0) #27
          to label %bb19 unwind label %terminate

cleanup:                                          ; preds = %bb10, %bb8, %bb6, %bb5, %bb23
  %5 = phi i8 [ 0, %bb10 ], [ 1, %bb8 ], [ 1, %bb6 ], [ 1, %bb5 ], [ 1, %bb23 ]
  %6 = landingpad { ptr, i32 }
          cleanup
  br label %bb21

bb1:                                              ; preds = %bb23
  store ptr %2, ptr %_2, align 8
  %.not3 = icmp eq ptr %2, null
  br i1 %.not3, label %bb5, label %bb2

bb2:                                              ; preds = %bb1
  store ptr %2, ptr %_thread, align 8
  store ptr @alloc_8f2b267b2da59f0ca40e685edf28fc06, ptr %_10, align 8
  %7 = getelementptr inbounds i8, ptr %_10, i64 8
  store i64 1, ptr %7, align 8
  %8 = getelementptr inbounds i8, ptr %_10, i64 32
  store ptr null, ptr %8, align 8
  %9 = getelementptr inbounds i8, ptr %_10, i64 16
  store ptr %_12, ptr %9, align 8
  %10 = getelementptr inbounds i8, ptr %_10, i64 24
  store i64 0, ptr %10, align 8
  %11 = invoke fastcc ptr @_ZN3std2io5Write9write_fmt17heb8534a9107a4aeaE(ptr nonnull align 1 %_12, ptr nonnull align 8 %_10)
          to label %bb3 unwind label %bb12

bb5:                                              ; preds = %bb1
  invoke fastcc void @"_ZN4core3ptr79drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..thread..Thread$GT$$GT$17h2e9c1c66e03e1982E"(ptr nonnull align 8 %_2)
          to label %bb6 unwind label %cleanup

bb12:                                             ; preds = %bb4, %bb3, %bb2
  %12 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %_thread) #27
          to label %bb21 unwind label %terminate

bb3:                                              ; preds = %bb2
  store ptr %11, ptr %_8, align 8
  invoke fastcc void @"_ZN4core3ptr81drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..io..error..Error$GT$$GT$17h2b54edf66f866416E"(ptr nonnull align 8 %_8)
          to label %bb4 unwind label %bb12

bb4:                                              ; preds = %bb3
  invoke void @_ZN3std3sys3pal4unix14abort_internal17h25c400c692191a4eE() #25
          to label %unreachable unwind label %bb12

unreachable:                                      ; preds = %bb4
  unreachable

terminate:                                        ; preds = %bb16, %bb18, %bb12, %bb21
  %13 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb6:                                              ; preds = %bb5
  %14 = invoke { ptr, i64 } @_ZN3std6thread6Thread5cname17hca32b5d6c9df10e2E(ptr nonnull align 8 %0)
          to label %bb7 unwind label %cleanup

bb7:                                              ; preds = %bb6
  %15 = extractvalue { ptr, i64 } %14, 0
  %.not4 = icmp eq ptr %15, null
  br i1 %.not4, label %bb9, label %bb8

bb8:                                              ; preds = %bb7
  %16 = extractvalue { ptr, i64 } %14, 1
  invoke void @_ZN3std3sys3pal4unix6thread6Thread8set_name17hce1fbddfa3b983c8E(ptr nonnull align 1 %15, i64 %16)
          to label %bb9 unwind label %cleanup

bb9:                                              ; preds = %bb8, %bb7
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %_23, ptr noundef nonnull align 8 dereferenceable(32) %_1, i64 32, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %f, ptr noundef nonnull align 8 dereferenceable(32) %_23, i64 32, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %_57, ptr noundef nonnull align 8 dereferenceable(32) %f, i64 32, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %data, ptr noundef nonnull align 8 dereferenceable(32) %_57, i64 32, i1 false)
  %17 = call fastcc i32 @__rust_try(ptr nonnull @_ZN3std9panicking3try7do_call17hf55a4c458e1d09b8E, ptr nonnull %data, ptr nonnull @_ZN3std9panicking3try8do_catch17hfa034ed78772488fE), !range !5
  %18 = icmp eq i32 %17, 0
  br i1 %18, label %bb27, label %bb28

bb27:                                             ; preds = %bb9
  br label %bb29

bb28:                                             ; preds = %bb9
  %slot.0 = load ptr, ptr %data, align 8
  %19 = getelementptr inbounds i8, ptr %data, i64 8
  %slot.1 = load ptr, ptr %19, align 8
  br label %bb29

bb29:                                             ; preds = %bb28, %bb27
  %_25.1 = phi ptr [ %slot.1, %bb28 ], [ undef, %bb27 ]
  %_25.0 = phi ptr [ %slot.0, %bb28 ], [ null, %bb27 ]
  %20 = getelementptr inbounds i8, ptr %_24, i64 8
  store ptr %_25.0, ptr %20, align 8
  %21 = getelementptr inbounds i8, ptr %_24, i64 16
  store ptr %_25.1, ptr %21, align 8
  store i64 1, ptr %_24, align 8
  %22 = getelementptr inbounds i8, ptr %_1, i64 40
  %_68 = load ptr, ptr %22, align 8
  %_69 = getelementptr inbounds i8, ptr %_68, i64 24
  invoke fastcc void @"_ZN4core3ptr158drop_in_place$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$17h37a57b6bef66a26aE"(ptr nonnull align 8 %_69)
          to label %bb10 unwind label %bb11

bb11:                                             ; preds = %bb29
  %23 = landingpad { ptr, i32 }
          cleanup
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_69, ptr noundef nonnull align 8 dereferenceable(24) %_24, i64 24, i1 false)
  br label %bb21

bb10:                                             ; preds = %bb29
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %_69, ptr noundef nonnull align 8 dereferenceable(24) %_24, i64 24, i1 false)
  %24 = load ptr, ptr %22, align 8
  store ptr %24, ptr %_x, align 8
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %_x)
          to label %bb30 unwind label %cleanup

bb30:                                             ; preds = %bb10
  call fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %0)
  ret void

bb19:                                             ; preds = %bb21
  %25 = and i8 %4, 1
  %.not = icmp eq i8 %25, 0
  br i1 %.not, label %bb17, label %bb20

bb17:                                             ; preds = %bb20, %bb19
  br i1 %.not, label %bb15, label %bb18

bb20:                                             ; preds = %bb19
  %26 = getelementptr inbounds i8, ptr %_1, i64 48
  br label %bb17

bb15:                                             ; preds = %bb18, %bb17
  %27 = and i8 %3, 1
  %.not2 = icmp eq i8 %27, 0
  br i1 %.not2, label %bb13, label %bb16

bb18:                                             ; preds = %bb17
  invoke fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..thread..spawnhook..ChildSpawnHooks$GT$17h039b0efcd36dfe7cE"(ptr nonnull align 8 %_1) #27
          to label %bb15 unwind label %terminate

bb13:                                             ; preds = %bb16, %bb15
  resume { ptr, i32 } %.pn

bb16:                                             ; preds = %bb15
  %28 = getelementptr inbounds i8, ptr %_1, i64 40
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %28) #27
          to label %bb13 unwind label %terminate
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc { i64, i64 } @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$17h10f437664f23c603E"(ptr align 8 %s) unnamed_addr #1 personality ptr @rust_eh_personality {
bb6:
  %self2 = alloca [16 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %0 = getelementptr inbounds i8, ptr %s, i64 8
  %_11 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %s, i64 16
  %len = load i64, ptr %1, align 8
  tail call fastcc void @_ZN4core5slice3raw14from_raw_parts18precondition_check17hc7e2d44716b4ce50E(ptr %_11, i64 1, i64 1, i64 %len) #26
  invoke void @_ZN3std3sys6os_str5bytes5Slice6to_str17hdd431c78496aee09E(ptr nonnull sret([24 x i8]) align 8 %self1, ptr align 1 %_11, i64 %len)
          to label %bb7 unwind label %bb2

bb2:                                              ; preds = %bb6
  %2 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr47drop_in_place$LT$std..ffi..os_str..OsString$GT$17h301ff3c21b971f22E"(ptr nonnull align 8 %s) #27
          to label %bb3 unwind label %terminate

bb7:                                              ; preds = %bb6
  %_20 = load i64, ptr %self1, align 8
  %3 = icmp eq i64 %_20, 0
  br i1 %3, label %bb10, label %bb11

bb10:                                             ; preds = %bb7
  %4 = getelementptr inbounds i8, ptr %self1, i64 8
  %x.0 = load ptr, ptr %4, align 8
  %5 = getelementptr inbounds i8, ptr %self1, i64 16
  %x.1 = load i64, ptr %5, align 8
  call fastcc void @"_ZN4core3num23_$LT$impl$u20$usize$GT$16from_ascii_radix17h58bd50d99f22d897E"(ptr nonnull sret([16 x i8]) align 8 %self2, ptr align 1 %x.0, i64 %x.1, i32 10)
  br label %bb12

bb12:                                             ; preds = %bb10
  %6 = load i8, ptr %self2, align 8
  %7 = and i8 %6, 1
  %8 = icmp eq i8 %7, 0
  br i1 %8, label %bb14, label %bb11

bb14:                                             ; preds = %bb12
  %9 = getelementptr inbounds i8, ptr %self2, i64 8
  %x = load i64, ptr %9, align 8
  br label %bb11

bb11:                                             ; preds = %bb14, %bb12, %bb7
  %10 = phi i64 [ undef, %bb7 ], [ %x, %bb14 ], [ undef, %bb12 ]
  %storemerge1 = phi i64 [ 0, %bb7 ], [ 1, %bb14 ], [ 0, %bb12 ]
  call fastcc void @"_ZN4core3ptr47drop_in_place$LT$std..ffi..os_str..OsString$GT$17h301ff3c21b971f22E"(ptr nonnull align 8 %s)
  %11 = insertvalue { i64, i64 } poison, i64 %storemerge1, 0
  %12 = insertvalue { i64, i64 } %11, i64 %10, 1
  ret { i64, i64 } %12

terminate:                                        ; preds = %bb2
  %13 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb3:                                              ; preds = %bb2
  resume { ptr, i32 } %2
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$17h9779da2d25f6f67eE"(ptr nocapture readonly align 8 %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %_3 = alloca [32 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %_3, ptr noundef nonnull align 8 dereferenceable(32) %_1, i64 32, i1 false)
  invoke fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h3982050efbe7c645E(ptr nonnull align 8 %_3)
          to label %bb1 unwind label %bb5

bb5:                                              ; preds = %bb1, %start
  %0 = landingpad { ptr, i32 }
          cleanup
  resume { ptr, i32 } %0

bb1:                                              ; preds = %start
  invoke fastcc void @_ZN3std3sys9backtrace28__rust_begin_short_backtrace17h1b284b508daf9e7dE()
          to label %bb2 unwind label %bb5

bb2:                                              ; preds = %bb1
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$28_$u7b$$u7b$closure$u7d$$u7d$17hb86f4ca75b14e330E"(ptr nocapture readonly align 8 %_1) unnamed_addr #1 {
start:
  %_2 = alloca [32 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %_2, ptr noundef nonnull align 8 dereferenceable(32) %_1, i64 32, i1 false)
  call void @_ZN3std6thread9spawnhook15ChildSpawnHooks3run17h425aef56fe9844afE(ptr nonnull align 8 %_2)
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_ZN3std9panicking3try7do_call17h8c94593b6a64b290E(ptr nocapture readonly %data) unnamed_addr #1 {
start:
  %f = load ptr, ptr %data, align 8
  tail call fastcc void @"_ZN115_$LT$core..panic..unwind_safe..AssertUnwindSafe$LT$F$GT$$u20$as$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$GT$9call_once17hf6d2c2a784825dcfE"(ptr align 8 %f)
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_ZN3std9panicking3try7do_call17hf55a4c458e1d09b8E(ptr nocapture readonly %data) unnamed_addr #1 {
start:
  %f = alloca [32 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(32) %f, ptr noundef nonnull align 8 dereferenceable(32) %data, i64 32, i1 false)
  call fastcc void @"_ZN115_$LT$core..panic..unwind_safe..AssertUnwindSafe$LT$F$GT$$u20$as$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$GT$9call_once17h4b20e9d8f17a7a63E"(ptr nonnull align 8 %f)
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_ZN3std9panicking3try8do_catch17hc6ff5cd52ec4bf08E(ptr nocapture writeonly %data, ptr %payload) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = invoke { ptr, ptr } @_ZN3std9panicking3try7cleanup17h500d8d6106d9439cE(ptr %payload)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking19panic_cannot_unwind17h8c0d27499c4c90faE() #28
  unreachable

bb1:                                              ; preds = %start
  %obj.0 = extractvalue { ptr, ptr } %0, 0
  %obj.1 = extractvalue { ptr, ptr } %0, 1
  store ptr %obj.0, ptr %data, align 8
  %2 = getelementptr inbounds i8, ptr %data, i64 8
  store ptr %obj.1, ptr %2, align 8
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_ZN3std9panicking3try8do_catch17hfa034ed78772488fE(ptr nocapture writeonly %data, ptr %payload) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = invoke { ptr, ptr } @_ZN3std9panicking3try7cleanup17h500d8d6106d9439cE(ptr %payload)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking19panic_cannot_unwind17h8c0d27499c4c90faE() #28
  unreachable

bb1:                                              ; preds = %start
  %obj.0 = extractvalue { ptr, ptr } %0, 0
  %obj.1 = extractvalue { ptr, ptr } %0, 1
  store ptr %obj.0, ptr %data, align 8
  %2 = getelementptr inbounds i8, ptr %data, i64 8
  store ptr %obj.1, ptr %2, align 8
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN48_$LT$$RF$A$u20$as$u20$core..alloc..Allocator$GT$10deallocate17h51a04f32cba77434E"(ptr nocapture readonly align 8 %self, ptr %ptr, i64 %layout.0, i64 %layout.1) unnamed_addr #0 {
start:
  %_4 = load ptr, ptr %self, align 8
  tail call fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17he925fc5f757990baE"(ptr align 1 %_4, ptr %ptr, i64 %layout.0, i64 %layout.1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_ZN4core3fmt5Write10write_char17h9e60ace3dc99d317E(ptr nocapture align 8 %self, i32 %c) unnamed_addr #2 {
start:
  %_6 = alloca [4 x i8], align 4
  store i32 0, ptr %_6, align 4
  %0 = call fastcc { ptr, i64 } @_ZN4core4char7methods15encode_utf8_raw17hff6ba578a788bc55E(i32 %c, ptr nonnull align 1 %_6, i64 4)
  %v.0 = extractvalue { ptr, i64 } %0, 0
  %v.1 = extractvalue { ptr, i64 } %0, 1
  %_0 = call zeroext i1 @"_ZN80_$LT$std..io..Write..write_fmt..Adapter$LT$T$GT$$u20$as$u20$core..fmt..Write$GT$9write_str17h78fc1186f9ea9958E"(ptr align 8 %self, ptr align 1 %v.0, i64 %v.1)
  ret i1 %_0
}

; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_ZN4core3fmt5Write9write_fmt17h874f2e10001c9a4bE(ptr align 8 %self, ptr nocapture readonly align 8 %args) unnamed_addr #2 {
start:
  %_0 = tail call fastcc zeroext i1 @"_ZN75_$LT$$RF$mut$u20$W$u20$as$u20$core..fmt..Write..write_fmt..SpecWriteFmt$GT$14spec_write_fmt17h562ecfdf267864aeE"(ptr align 8 %self, ptr align 8 %args)
  ret i1 %_0
}

; Function Attrs: inlinehint nofree nosync nounwind nonlazybind memory(read, argmem: readwrite, inaccessiblemem: none) uwtable
define internal fastcc void @"_ZN4core3num23_$LT$impl$u20$usize$GT$16from_ascii_radix17h58bd50d99f22d897E"(ptr nocapture writeonly sret([16 x i8]) align 8 %_0, ptr nocapture readonly align 1 %src.0, i64 %src.1, i32 %radix) unnamed_addr #5 {
bb3:
  switch i64 %src.1, label %bb9thread-pre-split [
    i64 0, label %bb4
    i64 1, label %bb7
  ]

bb4:                                              ; preds = %bb3
  %0 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 0, ptr %0, align 1
  store i8 1, ptr %_0, align 8
  br label %bb31

bb31:                                             ; preds = %bb17, %bb26, %bb24, %bb22, %bb28, %bb12, %bb4
  ret void

bb7:                                              ; preds = %bb3
  %1 = load i8, ptr %src.0, align 1
  switch i8 %1, label %bb9 [
    i8 43, label %bb12
    i8 45, label %bb12
  ]

bb12:                                             ; preds = %bb7, %bb7
  %2 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 1, ptr %2, align 1
  store i8 1, ptr %_0, align 8
  br label %bb31

bb9thread-pre-split:                              ; preds = %bb3
  %.pr = load i8, ptr %src.0, align 1
  br label %bb9

bb9:                                              ; preds = %bb9thread-pre-split, %bb7
  %3 = phi i8 [ %.pr, %bb9thread-pre-split ], [ %1, %bb7 ]
  %cond = icmp eq i8 %3, 43
  br i1 %cond, label %bb42, label %bb40

bb42:                                             ; preds = %bb9
  %rest.0 = getelementptr inbounds i8, ptr %src.0, i64 1
  %rest.1 = add i64 %src.1, -1
  %4 = icmp ult i64 %rest.1, 17
  br i1 %4, label %bb13.preheader, label %bb19.preheader

bb13.preheader:                                   ; preds = %bb40, %bb42
  %5 = phi ptr [ %src.0, %bb40 ], [ %rest.0, %bb42 ]
  %_185 = phi i64 [ %src.1, %bb40 ], [ %rest.1, %bb42 ]
  %_196.not = icmp eq i64 %_185, 0
  br i1 %_196.not, label %bb28, label %bb14

bb40:                                             ; preds = %bb9
  %6 = icmp ult i64 %src.1, 17
  br i1 %6, label %bb13.preheader, label %bb19.preheader

bb19.preheader:                                   ; preds = %bb40, %bb42
  %7 = phi ptr [ %src.0, %bb40 ], [ %rest.0, %bb42 ]
  %_352 = phi i64 [ %src.1, %bb40 ], [ %rest.1, %bb42 ]
  %_363.not = icmp eq i64 %_352, 0
  br i1 %_363.not, label %bb28, label %bb20

bb28:                                             ; preds = %bb18, %bb27, %bb19.preheader, %bb13.preheader
  %_65 = phi i64 [ 0, %bb19.preheader ], [ %_78, %bb27 ], [ 0, %bb13.preheader ], [ %26, %bb18 ]
  %8 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %_65, ptr %8, align 8
  store i8 0, ptr %_0, align 8
  br label %bb31

bb20:                                             ; preds = %bb27, %bb19.preheader
  %value512 = phi i64 [ %value5, %bb27 ], [ undef, %bb19.preheader ]
  %self = phi i64 [ %_78, %bb27 ], [ 0, %bb19.preheader ]
  %9 = phi ptr [ %rest.03, %bb27 ], [ %7, %bb19.preheader ]
  %_354 = phi i64 [ %rest.14, %bb27 ], [ %_352, %bb19.preheader ]
  %rest.03 = getelementptr inbounds i8, ptr %9, i64 1
  %rest.14 = add i64 %_354, -1
  %10 = tail call { i64, i1 } @llvm.umul.with.overflow.i64(i64 %self, i64 10)
  %_71.1 = extractvalue { i64, i1 } %10, 1
  br i1 %_71.1, label %bb32, label %bb35

bb35:                                             ; preds = %bb20
  %_71.0 = extractvalue { i64, i1 } %10, 0
  br label %bb32

bb32:                                             ; preds = %bb35, %bb20
  %value5 = phi i64 [ %_71.0, %bb35 ], [ %value512, %bb20 ]
  %_45 = load i8, ptr %9, align 1
  %_44 = zext i8 %_45 to i32
  %11 = tail call fastcc { i32, i32 } @"_ZN4core4char7methods22_$LT$impl$u20$char$GT$8to_digit17h617139d967e3c611E"(i32 %_44, i32 10)
  %12 = extractvalue { i32, i32 } %11, 0
  %13 = icmp eq i32 %12, 0
  br i1 %13, label %bb22, label %bb23

bb22:                                             ; preds = %bb32
  %14 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 1, ptr %14, align 1
  store i8 1, ptr %_0, align 8
  br label %bb31

bb23:                                             ; preds = %bb32
  %15 = extractvalue { i32, i32 } %11, 1
  %x = zext i32 %15 to i64
  br i1 %_71.1, label %bb24, label %bb25

bb24:                                             ; preds = %bb23
  %16 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 2, ptr %16, align 1
  store i8 1, ptr %_0, align 8
  br label %bb31

bb25:                                             ; preds = %bb23
  %17 = tail call { i64, i1 } @llvm.uadd.with.overflow.i64(i64 %value5, i64 %x)
  %_77.1 = extractvalue { i64, i1 } %17, 1
  br i1 %_77.1, label %bb26, label %bb27

bb26:                                             ; preds = %bb25
  %18 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 2, ptr %18, align 1
  store i8 1, ptr %_0, align 8
  br label %bb31

bb27:                                             ; preds = %bb25
  %_78 = add nuw i64 %value5, %x
  %_36.not = icmp eq i64 %rest.14, 0
  br i1 %_36.not, label %bb28, label %bb20

bb14:                                             ; preds = %bb18, %bb13.preheader
  %_22 = phi i64 [ %26, %bb18 ], [ 0, %bb13.preheader ]
  %19 = phi ptr [ %rest.09, %bb18 ], [ %5, %bb13.preheader ]
  %_187 = phi i64 [ %rest.110, %bb18 ], [ %_185, %bb13.preheader ]
  %_26 = load i8, ptr %19, align 1
  %_25 = zext i8 %_26 to i32
  %20 = tail call fastcc { i32, i32 } @"_ZN4core4char7methods22_$LT$impl$u20$char$GT$8to_digit17h617139d967e3c611E"(i32 %_25, i32 10)
  %21 = extractvalue { i32, i32 } %20, 0
  %22 = icmp eq i32 %21, 0
  br i1 %22, label %bb17, label %bb18

bb17:                                             ; preds = %bb14
  %23 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 1, ptr %23, align 1
  store i8 1, ptr %_0, align 8
  br label %bb31

bb18:                                             ; preds = %bb14
  %24 = mul i64 %_22, 10
  %25 = extractvalue { i32, i32 } %20, 1
  %rest.110 = add i64 %_187, -1
  %rest.09 = getelementptr inbounds i8, ptr %19, i64 1
  %_30 = zext i32 %25 to i64
  %26 = add i64 %24, %_30
  %_19.not = icmp eq i64 %rest.110, 0
  br i1 %_19.not, label %bb28, label %bb14
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal i32 @"_ZN4core3ops8function6FnOnce40call_once$u7b$$u7b$vtable.shim$u7d$$u7d$17h13fb699842d95547E"(ptr nocapture readonly %_1) unnamed_addr #1 {
start:
  %0 = load ptr, ptr %_1, align 8
  %_0 = tail call fastcc i32 @_ZN4core3ops8function6FnOnce9call_once17hb6d33f770e257950E(ptr %0)
  ret i32 0
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal void @"_ZN4core3ops8function6FnOnce40call_once$u7b$$u7b$vtable.shim$u7d$$u7d$17hb979d526f98512c9E"(ptr %_1) unnamed_addr #1 {
start:
  tail call fastcc void @"_ZN3std6thread7Builder16spawn_unchecked_28_$u7b$$u7b$closure$u7d$$u7d$17hab62b46161983737E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @_ZN4core3ops8function6FnOnce9call_once17h56a157ba2e54c574E(ptr nocapture readonly %_1) unnamed_addr #1 {
start:
  tail call void %_1()
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @_ZN4core3ops8function6FnOnce9call_once17h745e4844eb065469E(ptr align 8 %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %_1 = alloca [8 x i8], align 8
  store ptr %0, ptr %_1, align 8
  invoke fastcc void @"_ZN70_$LT$std..thread..Packet$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop28_$u7b$$u7b$closure$u7d$$u7d$17hb4fdd2b48b5b00e1E"(ptr nonnull align 8 %_1)
          to label %bb1 unwind label %bb3

bb3:                                              ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  resume { ptr, i32 } %1

bb1:                                              ; preds = %start
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc i32 @_ZN4core3ops8function6FnOnce9call_once17hb6d33f770e257950E(ptr %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %_1 = alloca [8 x i8], align 8
  store ptr %0, ptr %_1, align 8
  %_0 = invoke i32 @"_ZN3std2rt10lang_start28_$u7b$$u7b$closure$u7d$$u7d$17h08e8682a1011dfa5E"(ptr nonnull align 8 %_1)
          to label %bb1 unwind label %bb3

bb3:                                              ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  resume { ptr, i32 } %1

bb1:                                              ; preds = %start
  ret i32 undef
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr101drop_in_place$LT$std..io..error..ErrorData$LT$alloc..boxed..Box$LT$std..io..error..Custom$GT$$GT$$GT$17h23c4518f800fca90E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  %0 = load i8, ptr %_1, align 8
  switch i8 %0, label %bb2 [
    i8 0, label %bb1
    i8 1, label %bb1
    i8 2, label %bb1
  ]

bb2:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  tail call fastcc void @"_ZN4core3ptr68drop_in_place$LT$alloc..boxed..Box$LT$std..io..error..Custom$GT$$GT$17h68da2fb2a51c4a0fE"(ptr nonnull align 8 %1)
  br label %bb1

bb1:                                              ; preds = %bb2, %start, %start, %start
  ret void
}

; Function Attrs: nounwind nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr103drop_in_place$LT$alloc..sync..Weak$LT$std..thread..scoped..ScopeData$C$$RF$alloc..alloc..Global$GT$$GT$17h0686a1adcb5a1612E"(ptr nocapture readonly align 8 %_1) unnamed_addr #6 {
start:
  tail call fastcc void @"_ZN72_$LT$alloc..sync..Weak$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hd5da34e8ffdd3ff7E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr103drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..scoped..ScopeData$GT$$GT$$GT$17hc0ac9c13480a5c6dE"(ptr align 8 %_1) unnamed_addr #2 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = icmp eq ptr %0, null
  br i1 %1, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr75drop_in_place$LT$alloc..sync..Arc$LT$std..thread..scoped..ScopeData$GT$$GT$17h56a09485bd9c520cE"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr106drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..spawnhook..SpawnHook$GT$$GT$$GT$17h0082e064cd970aabE"(ptr align 8 %_1) unnamed_addr #2 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = icmp eq ptr %0, null
  br i1 %1, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr78drop_in_place$LT$alloc..sync..Arc$LT$std..thread..spawnhook..SpawnHook$GT$$GT$17hcb3e509cfeb14974E"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: nounwind nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr108drop_in_place$LT$alloc..sync..Weak$LT$std..thread..Packet$LT$$LP$$RP$$GT$$C$$RF$alloc..alloc..Global$GT$$GT$17h5c77b146c4c9bfa5E"(ptr nocapture readonly align 8 %_1) unnamed_addr #6 {
start:
  tail call fastcc void @"_ZN72_$LT$alloc..sync..Weak$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h03dd31d7779be0b1E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr118drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..error..Error$u2b$core..marker..Sync$u2b$core..marker..Send$GT$$GT$17hdb77aa203ffaa885E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 8
  %_6.1 = load ptr, ptr %0, align 8
  %1 = load ptr, ptr %_6.1, align 8, !invariant.load !6
  %.not = icmp eq ptr %1, null
  br i1 %.not, label %bb3, label %is_not_null

is_not_null:                                      ; preds = %start
  %_6.0 = load ptr, ptr %_1, align 8
  invoke void %1(ptr %_6.0)
          to label %bb3 unwind label %bb4

bb3:                                              ; preds = %is_not_null, %start
  tail call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17ha4eb66296ea916daE"(ptr nonnull align 8 %_1)
  ret void

bb4:                                              ; preds = %is_not_null
  %2 = landingpad { ptr, i32 }
          cleanup
  call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17ha4eb66296ea916daE"(ptr nonnull align 8 %_1) #27
  br label %bb1

bb1:                                              ; preds = %bb4
  resume { ptr, i32 } %2
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr130drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$17h2019198db3dcac64E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = icmp eq ptr %0, null
  br i1 %1, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  tail call void @"_ZN4core3ptr91drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$17h0f56da129201f3ceE"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: nonlazybind uwtable
define internal void @"_ZN4core3ptr148drop_in_place$LT$std..thread..Builder..spawn_unchecked_$LT$thread..main..$u7b$$u7b$closure$u7d$$u7d$$C$$LP$$RP$$GT$..$u7b$$u7b$closure$u7d$$u7d$$GT$17h1ecf5e9cb75a3b89E"(ptr align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 32
  invoke fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %0)
          to label %bb8 unwind label %bb5

bb5:                                              ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = getelementptr inbounds i8, ptr %_1, i64 48
  br label %bb4

bb8:                                              ; preds = %start
  %3 = getelementptr inbounds i8, ptr %_1, i64 48
  br label %bb7

bb4:                                              ; preds = %bb5
  invoke fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..thread..spawnhook..ChildSpawnHooks$GT$17h039b0efcd36dfe7cE"(ptr align 8 %_1) #27
          to label %bb3 unwind label %terminate

bb7:                                              ; preds = %bb8
  invoke fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..thread..spawnhook..ChildSpawnHooks$GT$17h039b0efcd36dfe7cE"(ptr align 8 %_1)
          to label %bb6 unwind label %cleanup2

bb3:                                              ; preds = %cleanup2, %bb4
  %.pn2 = phi { ptr, i32 } [ %5, %cleanup2 ], [ %1, %bb4 ]
  %4 = getelementptr inbounds i8, ptr %_1, i64 40
  invoke fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %4) #27
          to label %bb1 unwind label %terminate

cleanup2:                                         ; preds = %bb7
  %5 = landingpad { ptr, i32 }
          cleanup
  br label %bb3

bb6:                                              ; preds = %bb7
  %6 = getelementptr inbounds i8, ptr %_1, i64 40
  tail call fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr nonnull align 8 %6)
  ret void

terminate:                                        ; preds = %bb3, %bb4
  %7 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb1:                                              ; preds = %bb3
  resume { ptr, i32 } %.pn2
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr154drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$17hd4e4a29be961dae9E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 8
  %_6.1 = load ptr, ptr %0, align 8
  %1 = load ptr, ptr %_6.1, align 8, !invariant.load !6
  %.not = icmp eq ptr %1, null
  br i1 %.not, label %bb3, label %is_not_null

is_not_null:                                      ; preds = %start
  %_6.0 = load ptr, ptr %_1, align 8
  invoke void %1(ptr %_6.0)
          to label %bb3 unwind label %bb4

bb3:                                              ; preds = %is_not_null, %start
  tail call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17he24ea6330fa3c515E"(ptr nonnull align 8 %_1)
  ret void

bb4:                                              ; preds = %is_not_null
  %2 = landingpad { ptr, i32 }
          cleanup
  call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17he24ea6330fa3c515E"(ptr nonnull align 8 %_1) #27
  br label %bb1

bb1:                                              ; preds = %bb4
  resume { ptr, i32 } %2
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr158drop_in_place$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$17h37a57b6bef66a26aE"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  %_2 = load i64, ptr %_1, align 8
  %0 = icmp eq i64 %_2, 0
  br i1 %0, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  tail call fastcc void @"_ZN4core3ptr130drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$17h2019198db3dcac64E"(ptr nonnull align 8 %1)
  br label %bb1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr164drop_in_place$LT$$u5b$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$u5d$$GT$17h0a6bb440c6ae9761E"(ptr nocapture readonly align 8 %_1.0, i64 %_1.1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  br label %bb6

bb6:                                              ; preds = %bb5, %start
  %0 = phi i64 [ %1, %bb5 ], [ 0, %start ]
  %_7 = icmp eq i64 %0, %_1.1
  br i1 %_7, label %bb1, label %bb5

bb5:                                              ; preds = %bb6
  %_6 = getelementptr inbounds %"alloc::boxed::Box<dyn core::ops::function::FnOnce() + core::marker::Send>", ptr %_1.0, i64 %0
  %1 = add i64 %0, 1
  invoke fastcc void @"_ZN4core3ptr154drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$17hd4e4a29be961dae9E"(ptr align 8 %_6)
          to label %bb6 unwind label %cleanup

bb1:                                              ; preds = %bb6
  ret void

bb4:                                              ; preds = %bb3, %cleanup
  %2 = phi i64 [ %4, %bb3 ], [ %1, %cleanup ]
  %_5 = icmp eq i64 %2, %_1.1
  br i1 %_5, label %bb2, label %bb3

cleanup:                                          ; preds = %bb5
  %3 = landingpad { ptr, i32 }
          cleanup
  br label %bb4

bb3:                                              ; preds = %bb4
  %_4 = getelementptr inbounds %"alloc::boxed::Box<dyn core::ops::function::FnOnce() + core::marker::Send>", ptr %_1.0, i64 %2
  %4 = add i64 %2, 1
  invoke fastcc void @"_ZN4core3ptr154drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$17hd4e4a29be961dae9E"(ptr align 8 %_4) #27
          to label %bb4 unwind label %terminate

bb2:                                              ; preds = %bb4
  resume { ptr, i32 } %3

terminate:                                        ; preds = %bb3
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr177drop_in_place$LT$alloc..vec..Vec$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$$GT$17hbe3e4efac2241497E"(ptr align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  invoke fastcc void @"_ZN70_$LT$alloc..vec..Vec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h09d5b03be5ab6e32E"(ptr align 8 %_1)
          to label %bb4 unwind label %bb3

bb3:                                              ; preds = %start
  %0 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr184drop_in_place$LT$alloc..raw_vec..RawVec$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$$GT$17h836ca2e702809293E"(ptr align 8 %_1) #27
          to label %bb1 unwind label %terminate

bb4:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr184drop_in_place$LT$alloc..raw_vec..RawVec$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$$GT$17h836ca2e702809293E"(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb1:                                              ; preds = %bb3
  resume { ptr, i32 } %0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr184drop_in_place$LT$alloc..raw_vec..RawVec$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$$GT$17h836ca2e702809293E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN77_$LT$alloc..raw_vec..RawVec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hb3bc9446545e7c46E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr188drop_in_place$LT$core..cell..UnsafeCell$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$$GT$17h5d0a955176eb080dE"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr158drop_in_place$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$17h37a57b6bef66a26aE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr85drop_in_place$LT$core..pin..Pin$LT$alloc..sync..Arc$LT$std..thread..Inner$GT$$GT$$GT$17hadbe8204864d3ca1E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr42drop_in_place$LT$alloc..string..String$GT$17hf39a487f7e726a99E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr46drop_in_place$LT$alloc..vec..Vec$LT$u8$GT$$GT$17h16a33661f734ccb0E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal void @"_ZN4core3ptr42drop_in_place$LT$std..io..error..Error$GT$17hd3f18b1bbbd02253E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr57drop_in_place$LT$std..io..error..repr_bitpacked..Repr$GT$17hecad4bb8de496324E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr43drop_in_place$LT$std..io..error..Custom$GT$17hbb055e4c6b966165E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr118drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..error..Error$u2b$core..marker..Sync$u2b$core..marker..Send$GT$$GT$17hdb77aa203ffaa885E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr46drop_in_place$LT$alloc..vec..Vec$LT$u8$GT$$GT$17h16a33661f734ccb0E"(ptr align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  invoke void @"_ZN70_$LT$alloc..vec..Vec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hdafbdf76617cbe5cE"(ptr align 8 %_1)
          to label %bb4 unwind label %bb3

bb3:                                              ; preds = %start
  %0 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr53drop_in_place$LT$alloc..raw_vec..RawVec$LT$u8$GT$$GT$17hda4feb8b8d8a7814E"(ptr align 8 %_1) #27
          to label %bb1 unwind label %terminate

bb4:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr53drop_in_place$LT$alloc..raw_vec..RawVec$LT$u8$GT$$GT$17hda4feb8b8d8a7814E"(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb1:                                              ; preds = %bb3
  resume { ptr, i32 } %0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr47drop_in_place$LT$std..ffi..os_str..OsString$GT$17h301ff3c21b971f22E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr49drop_in_place$LT$std..sys..os_str..bytes..Buf$GT$17h3275212ffe66a689E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr49drop_in_place$LT$std..sys..os_str..bytes..Buf$GT$17h3275212ffe66a689E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr46drop_in_place$LT$alloc..vec..Vec$LT$u8$GT$$GT$17h16a33661f734ccb0E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr51drop_in_place$LT$std..thread..scoped..ScopeData$GT$17h544f7d1469114e8dE"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr53drop_in_place$LT$alloc..raw_vec..RawVec$LT$u8$GT$$GT$17hda4feb8b8d8a7814E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call void @"_ZN77_$LT$alloc..raw_vec..RawVec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17ha3d01cf7b1872167E"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr55drop_in_place$LT$std..thread..spawnhook..SpawnHooks$GT$17h022da4e121c8459fE"(ptr align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  invoke void @"_ZN76_$LT$std..thread..spawnhook..SpawnHooks$u20$as$u20$core..ops..drop..Drop$GT$4drop17h773d104eda8c2034E"(ptr align 8 %_1)
          to label %bb4 unwind label %bb3

bb3:                                              ; preds = %start
  %0 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr106drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..spawnhook..SpawnHook$GT$$GT$$GT$17h0082e064cd970aabE"(ptr align 8 %_1) #27
          to label %bb1 unwind label %terminate

bb4:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr106drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..spawnhook..SpawnHook$GT$$GT$$GT$17h0082e064cd970aabE"(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb1:                                              ; preds = %bb3
  resume { ptr, i32 } %0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr56drop_in_place$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$17hc716877c6033c4f4E"(ptr align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  invoke fastcc void @"_ZN70_$LT$std..thread..Packet$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h0345576fc4f13f73E"(ptr align 8 %_1)
          to label %bb6 unwind label %bb4

bb4:                                              ; preds = %start
  %0 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr103drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..scoped..ScopeData$GT$$GT$$GT$17hc0ac9c13480a5c6dE"(ptr align 8 %_1) #27
          to label %bb3 unwind label %terminate

bb6:                                              ; preds = %start
  invoke fastcc void @"_ZN4core3ptr103drop_in_place$LT$core..option..Option$LT$alloc..sync..Arc$LT$std..thread..scoped..ScopeData$GT$$GT$$GT$17hc0ac9c13480a5c6dE"(ptr align 8 %_1)
          to label %bb5 unwind label %cleanup1

bb3:                                              ; preds = %cleanup1, %bb4
  %.pn = phi { ptr, i32 } [ %2, %cleanup1 ], [ %0, %bb4 ]
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  invoke fastcc void @"_ZN4core3ptr188drop_in_place$LT$core..cell..UnsafeCell$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$$GT$17h5d0a955176eb080dE"(ptr nonnull align 8 %1) #27
          to label %bb1 unwind label %terminate

cleanup1:                                         ; preds = %bb6
  %2 = landingpad { ptr, i32 }
          cleanup
  br label %bb3

bb5:                                              ; preds = %bb6
  %3 = getelementptr inbounds i8, ptr %_1, i64 8
  tail call fastcc void @"_ZN4core3ptr188drop_in_place$LT$core..cell..UnsafeCell$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$$GT$17h5d0a955176eb080dE"(ptr nonnull align 8 %3)
  ret void

terminate:                                        ; preds = %bb3, %bb4
  %4 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb1:                                              ; preds = %bb3
  resume { ptr, i32 } %.pn
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr57drop_in_place$LT$std..io..error..repr_bitpacked..Repr$GT$17hecad4bb8de496324E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN78_$LT$std..io..error..repr_bitpacked..Repr$u20$as$u20$core..ops..drop..Drop$GT$4drop17h616977a1b00fd71fE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr60drop_in_place$LT$std..thread..spawnhook..ChildSpawnHooks$GT$17h039b0efcd36dfe7cE"(ptr align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 24
  invoke fastcc void @"_ZN4core3ptr55drop_in_place$LT$std..thread..spawnhook..SpawnHooks$GT$17h022da4e121c8459fE"(ptr nonnull align 8 %0)
          to label %bb4 unwind label %bb3

bb3:                                              ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr177drop_in_place$LT$alloc..vec..Vec$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$$GT$17hbe3e4efac2241497E"(ptr align 8 %_1) #27
          to label %bb1 unwind label %terminate

bb4:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr177drop_in_place$LT$alloc..vec..Vec$LT$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$GT$$GT$17hbe3e4efac2241497E"(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %2 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb1:                                              ; preds = %bb3
  resume { ptr, i32 } %1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr63drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Inner$GT$$GT$17h0872b5ec4b766e9fE"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h31f085f71b12083aE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr68drop_in_place$LT$alloc..boxed..Box$LT$std..io..error..Custom$GT$$GT$17h68da2fb2a51c4a0fE"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_6 = load ptr, ptr %_1, align 8
  invoke fastcc void @"_ZN4core3ptr43drop_in_place$LT$std..io..error..Custom$GT$17hbb055e4c6b966165E"(ptr align 8 %_6)
          to label %bb3 unwind label %bb4

bb4:                                              ; preds = %start
  %0 = landingpad { ptr, i32 }
          cleanup
  call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17he28216c2f67e1e72E"(ptr nonnull align 8 %_1) #27
  br label %bb1

bb3:                                              ; preds = %start
  tail call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17he28216c2f67e1e72E"(ptr nonnull align 8 %_1)
  ret void

bb1:                                              ; preds = %bb4
  resume { ptr, i32 } %0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr70drop_in_place$LT$core..option..Option$LT$alloc..string..String$GT$$GT$17h630b414a4a417652E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  %0 = load i64, ptr %_1, align 8
  %1 = icmp eq i64 %0, -9223372036854775808
  br i1 %1, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr42drop_in_place$LT$alloc..string..String$GT$17hf39a487f7e726a99E"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr75drop_in_place$LT$alloc..sync..Arc$LT$std..thread..scoped..ScopeData$GT$$GT$17h56a09485bd9c520cE"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h7e61013fd46dfe9fE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr78drop_in_place$LT$alloc..sync..Arc$LT$std..thread..spawnhook..SpawnHook$GT$$GT$17hcb3e509cfeb14974E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h344f3e72efac57afE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr79drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..thread..Thread$GT$$GT$17h2e9c1c66e03e1982E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = icmp eq ptr %0, null
  br i1 %1, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  tail call fastcc void @"_ZN4core3ptr40drop_in_place$LT$std..thread..Thread$GT$17h0943a3f5175bd267E"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr80drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h6de5eae7048d58f4E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hef35f1cb1c67d64dE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr81drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..io..error..Error$GT$$GT$17h2b54edf66f866416E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = icmp eq ptr %0, null
  br i1 %1, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  tail call void @"_ZN4core3ptr42drop_in_place$LT$std..io..error..Error$GT$17hd3f18b1bbbd02253E"(ptr nonnull align 8 %_1)
  br label %bb1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr85drop_in_place$LT$alloc..sync..ArcInner$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$$GT$17h2bec30a02ae5674bE"(ptr align 8 %_1) unnamed_addr #2 {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 16
  tail call fastcc void @"_ZN4core3ptr56drop_in_place$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$17hc716877c6033c4f4E"(ptr nonnull align 8 %0)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr85drop_in_place$LT$core..pin..Pin$LT$alloc..sync..Arc$LT$std..thread..Inner$GT$$GT$$GT$17hadbe8204864d3ca1E"(ptr align 8 %_1) unnamed_addr #2 {
start:
  tail call fastcc void @"_ZN4core3ptr63drop_in_place$LT$alloc..sync..Arc$LT$std..thread..Inner$GT$$GT$17h0872b5ec4b766e9fE"(ptr align 8 %_1)
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h897756ce3b35f415E"(ptr readnone %ptr) unnamed_addr #0 {
start:
  %0 = icmp eq ptr %ptr, null
  br i1 %0, label %bb1, label %bb2

bb1:                                              ; preds = %start
  tail call void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr nonnull align 1 @alloc_20b3d155afd5c58c42e598b7e6d186ef, i64 93) #24
  unreachable

bb2:                                              ; preds = %start
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal void @"_ZN4core3ptr91drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$17h0f56da129201f3ceE"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 8
  %_6.1 = load ptr, ptr %0, align 8
  %1 = load ptr, ptr %_6.1, align 8, !invariant.load !6
  %.not = icmp eq ptr %1, null
  br i1 %.not, label %bb3, label %is_not_null

is_not_null:                                      ; preds = %start
  %_6.0 = load ptr, ptr %_1, align 8
  invoke void %1(ptr %_6.0)
          to label %bb3 unwind label %bb4

bb3:                                              ; preds = %is_not_null, %start
  tail call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h789e83c704d201ceE"(ptr nonnull align 8 %_1)
  ret void

bb4:                                              ; preds = %is_not_null
  %2 = landingpad { ptr, i32 }
          cleanup
  call fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h789e83c704d201ceE"(ptr nonnull align 8 %_1) #27
  br label %bb1

bb1:                                              ; preds = %bb4
  resume { ptr, i32 } %2
}

; Function Attrs: nonlazybind uwtable
define internal void @"_ZN4core3ptr97drop_in_place$LT$std..io..Write..write_fmt..Adapter$LT$std..sys..pal..unix..stdio..Stderr$GT$$GT$17h3feb79a655d2cd34E"(ptr nocapture readonly align 8 %_1) unnamed_addr #2 {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 8
  tail call fastcc void @"_ZN4core3ptr81drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..io..error..Error$GT$$GT$17h2b54edf66f866416E"(ptr nonnull align 8 %0)
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc { ptr, i64 } @_ZN4core4char7methods15encode_utf8_raw17hff6ba578a788bc55E(i32 %code, ptr align 1 %dst.0, i64 %dst.1) unnamed_addr #0 {
start:
  %_51 = icmp ult i32 %code, 128
  br i1 %_51, label %bb5, label %bb7

bb7:                                              ; preds = %start
  %_52 = icmp ult i32 %code, 2048
  br i1 %_52, label %bb4, label %bb8

bb8:                                              ; preds = %bb7
  %_53 = icmp ult i32 %code, 65536
  br i1 %_53, label %bb3, label %bb2

bb2:                                              ; preds = %bb8
  %_37 = lshr i32 %code, 18
  %0 = trunc i32 %_37 to i8
  %_35 = and i8 %0, 7
  %1 = or i8 %_35, -16
  store i8 %1, ptr %dst.0, align 1
  %_40 = lshr i32 %code, 12
  %2 = trunc i32 %_40 to i8
  %_38 = and i8 %2, 63
  %3 = getelementptr inbounds i8, ptr %dst.0, i64 1
  %4 = or i8 %_38, -128
  store i8 %4, ptr %3, align 1
  %_43 = lshr i32 %code, 6
  %5 = trunc i32 %_43 to i8
  %_41 = and i8 %5, 63
  %6 = getelementptr inbounds i8, ptr %dst.0, i64 2
  %7 = or i8 %_41, -128
  store i8 %7, ptr %6, align 1
  %8 = trunc i32 %code to i8
  %_44 = and i8 %8, 63
  %9 = getelementptr inbounds i8, ptr %dst.0, i64 3
  %10 = or i8 %_44, -128
  store i8 %10, ptr %9, align 1
  br label %bb15

bb3:                                              ; preds = %bb8
  %_25 = lshr i32 %code, 12
  %_23 = trunc i32 %_25 to i8
  %11 = or i8 %_23, -32
  store i8 %11, ptr %dst.0, align 1
  %_28 = lshr i32 %code, 6
  %12 = trunc i32 %_28 to i8
  %_26 = and i8 %12, 63
  %13 = getelementptr inbounds i8, ptr %dst.0, i64 1
  %14 = or i8 %_26, -128
  store i8 %14, ptr %13, align 1
  %15 = trunc i32 %code to i8
  %_29 = and i8 %15, 63
  %16 = getelementptr inbounds i8, ptr %dst.0, i64 2
  %17 = or i8 %_29, -128
  store i8 %17, ptr %16, align 1
  br label %bb15

bb4:                                              ; preds = %bb7
  %_17 = lshr i32 %code, 6
  %_15 = trunc i32 %_17 to i8
  %18 = or i8 %_15, -64
  store i8 %18, ptr %dst.0, align 1
  %19 = trunc i32 %code to i8
  %_18 = and i8 %19, 63
  %20 = getelementptr inbounds i8, ptr %dst.0, i64 1
  %21 = or i8 %_18, -128
  store i8 %21, ptr %20, align 1
  br label %bb15

bb5:                                              ; preds = %start
  %22 = trunc i32 %code to i8
  store i8 %22, ptr %dst.0, align 1
  br label %bb15

bb15:                                             ; preds = %bb5, %bb4, %bb3, %bb2
  %len8 = phi i64 [ 1, %bb5 ], [ 2, %bb4 ], [ 3, %bb3 ], [ 4, %bb2 ]
  tail call fastcc void @_ZN4core5slice3raw18from_raw_parts_mut18precondition_check17had51c81164b35f0cE(ptr nonnull %dst.0, i64 1, i64 1, i64 %len8) #26
  %23 = insertvalue { ptr, i64 } poison, ptr %dst.0, 0
  %24 = insertvalue { ptr, i64 } %23, i64 %len8, 1
  ret { ptr, i64 } %24
}

; Function Attrs: inlinehint mustprogress nofree norecurse nosync nounwind nonlazybind willreturn memory(none) uwtable
define internal fastcc { i32, i32 } @"_ZN4core4char7methods22_$LT$impl$u20$char$GT$8to_digit17h617139d967e3c611E"(i32 %self, i32 %radix) unnamed_addr #3 {
bb2:
  %0 = add nsw i32 %self, -48
  %_14 = icmp ult i32 %0, 10
  br i1 %_14, label %bb8, label %bb10

bb8:                                              ; preds = %bb2
  br label %bb10

bb10:                                             ; preds = %bb8, %bb2
  %storemerge = phi i32 [ 1, %bb8 ], [ 0, %bb2 ]
  %1 = insertvalue { i32, i32 } poison, i32 %storemerge, 0
  %2 = insertvalue { i32, i32 } %1, i32 %0, 1
  ret { i32, i32 } %2
}

; Function Attrs: inlinehint noreturn nounwind nonlazybind uwtable
define internal fastcc void @_ZN4core4hint21unreachable_unchecked18precondition_check17h3cb274b1f380a508E() unnamed_addr #7 {
start:
  tail call void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr nonnull align 1 @alloc_1eb6f53a157dccb32488e066ad957e6d, i64 82) #24
  unreachable
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc i64 @_ZN4core4sync6atomic11atomic_load17hfe4f0bc4fe7882afE(ptr nocapture readonly %dst, i8 %0) unnamed_addr #1 {
start:
  %_7 = alloca [48 x i8], align 8
  %_5 = alloca [48 x i8], align 8
  switch i8 %0, label %bb1 [
    i8 0, label %bb6
    i8 1, label %bb3
    i8 2, label %bb5
    i8 3, label %bb2
    i8 4, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb6:                                              ; preds = %start
  %1 = load atomic i64, ptr %dst monotonic, align 8
  br label %bb7

bb3:                                              ; preds = %start
  store ptr @alloc_b55f69a00b865c3d8c5f6dad0122f5bd, ptr %_5, align 8
  %2 = getelementptr inbounds i8, ptr %_5, i64 8
  store i64 1, ptr %2, align 8
  %3 = getelementptr inbounds i8, ptr %_5, i64 32
  store ptr null, ptr %3, align 8
  %4 = getelementptr inbounds i8, ptr %_5, i64 16
  store ptr inttoptr (i64 8 to ptr), ptr %4, align 8
  %5 = getelementptr inbounds i8, ptr %_5, i64 24
  store i64 0, ptr %5, align 8
  call void @_ZN4core9panicking9panic_fmt17h5764ee7030b7a73dE(ptr nonnull align 8 %_5, ptr nonnull align 8 @alloc_2e5165e798a1ab65e89eceade35624b4) #25
  unreachable

bb5:                                              ; preds = %start
  %6 = load atomic i64, ptr %dst acquire, align 8
  br label %bb7

bb2:                                              ; preds = %start
  store ptr @alloc_0175cc81e1f5c8f5b757d44420d81e68, ptr %_7, align 8
  %7 = getelementptr inbounds i8, ptr %_7, i64 8
  store i64 1, ptr %7, align 8
  %8 = getelementptr inbounds i8, ptr %_7, i64 32
  store ptr null, ptr %8, align 8
  %9 = getelementptr inbounds i8, ptr %_7, i64 16
  store ptr inttoptr (i64 8 to ptr), ptr %9, align 8
  %10 = getelementptr inbounds i8, ptr %_7, i64 24
  store i64 0, ptr %10, align 8
  call void @_ZN4core9panicking9panic_fmt17h5764ee7030b7a73dE(ptr nonnull align 8 %_7, ptr nonnull align 8 @alloc_0505b1abde04e3b99b7be173592321e8) #25
  unreachable

bb4:                                              ; preds = %start
  %11 = load atomic i64, ptr %dst seq_cst, align 8
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  %12 = phi i64 [ %11, %bb4 ], [ %6, %bb5 ], [ %1, %bb6 ]
  ret i64 %12
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @_ZN4core4sync6atomic12atomic_store17hfd39a06dd645a480E(ptr nocapture writeonly %dst, i64 %val, i8 %0) unnamed_addr #1 {
start:
  %_8 = alloca [48 x i8], align 8
  %_6 = alloca [48 x i8], align 8
  switch i8 %0, label %bb1 [
    i8 0, label %bb6
    i8 1, label %bb5
    i8 2, label %bb3
    i8 3, label %bb2
    i8 4, label %bb4
  ]

bb1:                                              ; preds = %start
  unreachable

bb6:                                              ; preds = %start
  store atomic i64 %val, ptr %dst monotonic, align 8
  br label %bb7

bb5:                                              ; preds = %start
  store atomic i64 %val, ptr %dst release, align 8
  br label %bb7

bb3:                                              ; preds = %start
  store ptr @alloc_d30e09dd75f4c40be0845475870856e6, ptr %_6, align 8
  %1 = getelementptr inbounds i8, ptr %_6, i64 8
  store i64 1, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %_6, i64 32
  store ptr null, ptr %2, align 8
  %3 = getelementptr inbounds i8, ptr %_6, i64 16
  store ptr inttoptr (i64 8 to ptr), ptr %3, align 8
  %4 = getelementptr inbounds i8, ptr %_6, i64 24
  store i64 0, ptr %4, align 8
  call void @_ZN4core9panicking9panic_fmt17h5764ee7030b7a73dE(ptr nonnull align 8 %_6, ptr nonnull align 8 @alloc_0c2cffb487da26716c43c70e3233f1f5) #25
  unreachable

bb2:                                              ; preds = %start
  store ptr @alloc_9b1e61e0572571d4b583b134cc9efd32, ptr %_8, align 8
  %5 = getelementptr inbounds i8, ptr %_8, i64 8
  store i64 1, ptr %5, align 8
  %6 = getelementptr inbounds i8, ptr %_8, i64 32
  store ptr null, ptr %6, align 8
  %7 = getelementptr inbounds i8, ptr %_8, i64 16
  store ptr inttoptr (i64 8 to ptr), ptr %7, align 8
  %8 = getelementptr inbounds i8, ptr %_8, i64 24
  store i64 0, ptr %8, align 8
  call void @_ZN4core9panicking9panic_fmt17h5764ee7030b7a73dE(ptr nonnull align 8 %_8, ptr nonnull align 8 @alloc_c500b24528a8c92aea747a8b80be70a1) #25
  unreachable

bb4:                                              ; preds = %start
  store atomic i64 %val, ptr %dst seq_cst, align 8
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  ret void
}

; Function Attrs: inlinehint mustprogress nofree norecurse nounwind nonlazybind willreturn memory(argmem: readwrite) uwtable
define internal fastcc { i64, i64 } @_ZN4core4sync6atomic23atomic_compare_exchange17h64c7a0ae03a9dce3E(ptr nocapture %dst, i64 %old, i64 %new, i8 %0, i8 %1) unnamed_addr #8 {
bb21:
  %2 = cmpxchg ptr %dst, i64 1, i64 -1 acquire monotonic, align 8
  %3 = extractvalue { i64, i1 } %2, 1
  br i1 %3, label %bb26, label %bb27

bb27:                                             ; preds = %bb21
  br label %bb28

bb26:                                             ; preds = %bb21
  br label %bb28

bb28:                                             ; preds = %bb26, %bb27
  %storemerge = phi i64 [ 1, %bb27 ], [ 0, %bb26 ]
  %4 = extractvalue { i64, i1 } %2, 0
  %5 = insertvalue { i64, i64 } poison, i64 %storemerge, 0
  %6 = insertvalue { i64, i64 } %5, i64 %4, 1
  ret { i64, i64 } %6
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 %size, i64 %align) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %_3 = invoke zeroext i1 @_ZN4core5alloc6layout6Layout19is_size_align_valid17h8c78d244ad032eaaE(i64 %size, i64 %align)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %0 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  tail call void @_ZN4core9panicking19panic_cannot_unwind17h8c0d27499c4c90faE() #28
  unreachable

bb1:                                              ; preds = %start
  br i1 %_3, label %bb2, label %bb3

bb3:                                              ; preds = %bb1
  tail call void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr nonnull align 1 @alloc_cd1513ae8d1ae22acf9342b8dfa1561d, i64 164) #24
  unreachable

bb2:                                              ; preds = %bb1
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @_ZN4core5slice3raw14from_raw_parts18precondition_check17hc7e2d44716b4ce50E(ptr readnone %data, i64 %size, i64 %align, i64 %len) unnamed_addr #0 personality ptr @rust_eh_personality {
bb6:
  %_9.not = icmp ne ptr %data, null
  %_7 = icmp sgt i64 %len, -1
  %or.cond = select i1 %_9.not, i1 %_7, i1 false
  br i1 %or.cond, label %bb2, label %bb5

bb2:                                              ; preds = %bb6
  ret void

bb5:                                              ; preds = %bb6
  tail call void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr nonnull align 1 @alloc_11195730e5236cfdc15ea13be1c301f9, i64 162) #24
  unreachable
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @_ZN4core5slice3raw18from_raw_parts_mut18precondition_check17had51c81164b35f0cE(ptr readnone %data, i64 %size, i64 %align, i64 %len) unnamed_addr #0 personality ptr @rust_eh_personality {
bb6:
  %_9.not = icmp ne ptr %data, null
  %_7 = icmp sgt i64 %len, -1
  %or.cond = select i1 %_9.not, i1 %_7, i1 false
  br i1 %or.cond, label %bb2, label %bb5

bb2:                                              ; preds = %bb6
  ret void

bb5:                                              ; preds = %bb6
  tail call void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr nonnull align 1 @alloc_d685bb4d9a1abf4f5af46d1af0d9ef8a, i64 166) #24
  unreachable
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN4core6result19Result$LT$T$C$E$GT$6expect17h3b3e34a57d136dbfE"(ptr nocapture writeonly sret([24 x i8]) align 8 %t, ptr nocapture readonly align 8 %self, ptr nocapture readnone align 1 %msg.0, i64 %msg.1, ptr nocapture readnone align 8 %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %e = alloca [8 x i8], align 8
  %1 = load ptr, ptr %self, align 8
  %.not = icmp eq ptr %1, null
  br i1 %.not, label %bb2, label %bb3

bb3:                                              ; preds = %start
  tail call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %t, ptr noundef nonnull align 8 dereferenceable(24) %self, i64 24, i1 false)
  ret void

bb2:                                              ; preds = %start
  %2 = getelementptr inbounds i8, ptr %self, i64 8
  %3 = load ptr, ptr %2, align 8
  store ptr %3, ptr %e, align 8
  invoke void @_ZN4core6result13unwrap_failed17h3ff7104a9ace307aE(ptr nonnull align 1 @alloc_e3605bf48dd8479a638909176cc37fce, i64 22, ptr nonnull align 1 %e, ptr nonnull align 8 @vtable.3, ptr nonnull align 8 @alloc_0670f3f8b9d77c864eeff909d1e24d48) #25
          to label %unreachable unwind label %bb4

bb4:                                              ; preds = %bb2
  %4 = landingpad { ptr, i32 }
          cleanup
  invoke void @"_ZN4core3ptr42drop_in_place$LT$std..io..error..Error$GT$17hd3f18b1bbbd02253E"(ptr nonnull align 8 %e) #27
          to label %bb5 unwind label %terminate

unreachable:                                      ; preds = %bb2
  unreachable

terminate:                                        ; preds = %bb4
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb5:                                              ; preds = %bb4
  resume { ptr, i32 } %4
}

; Function Attrs: inlinehint mustprogress nofree norecurse nosync nounwind nonlazybind willreturn memory(argmem: read) uwtable
define internal fastcc { ptr, i64 } @"_ZN55_$LT$$RF$T$u20$as$u20$core..convert..AsRef$LT$U$GT$$GT$6as_ref17h080c2bc2d1ed8ea5E"(ptr nocapture readonly align 8 %self) unnamed_addr #9 {
start:
  %_2.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_2.1 = load i64, ptr %0, align 8
  %1 = tail call fastcc { ptr, i64 } @"_ZN3std3ffi6os_str85_$LT$impl$u20$core..convert..AsRef$LT$std..ffi..os_str..OsStr$GT$$u20$for$u20$str$GT$6as_ref17h7933ef7b0ed900f8E"(ptr align 1 %_2.0, i64 %_2.1)
  ret { ptr, i64 } %1
}

; Function Attrs: noinline nonlazybind uwtable
define internal fastcc void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h749417f2978bbf1bE"(ptr align 8 %self) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
  %_weak = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
  %_4 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %_3, ptr %_weak, align 8
  %0 = getelementptr inbounds i8, ptr %_weak, i64 8
  store ptr %_4, ptr %0, align 8
  %_6 = getelementptr inbounds i8, ptr %_3, i64 16
  invoke fastcc void @"_ZN4core3ptr51drop_in_place$LT$std..thread..scoped..ScopeData$GT$17h544f7d1469114e8dE"(ptr nonnull align 8 %_6)
          to label %bb1 unwind label %bb3

bb3:                                              ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  call fastcc void @"_ZN4core3ptr103drop_in_place$LT$alloc..sync..Weak$LT$std..thread..scoped..ScopeData$C$$RF$alloc..alloc..Global$GT$$GT$17h0686a1adcb5a1612E"(ptr nonnull align 8 %_weak) #27
  br label %bb4

bb1:                                              ; preds = %start
  call fastcc void @"_ZN4core3ptr103drop_in_place$LT$alloc..sync..Weak$LT$std..thread..scoped..ScopeData$C$$RF$alloc..alloc..Global$GT$$GT$17h0686a1adcb5a1612E"(ptr nonnull align 8 %_weak)
  ret void

bb4:                                              ; preds = %bb3
  resume { ptr, i32 } %1
}

; Function Attrs: noinline nonlazybind uwtable
define internal fastcc void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17hf6e4b5fc0efee9fcE"(ptr align 8 %self) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
  %_weak = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
  %_4 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %_3, ptr %_weak, align 8
  %0 = getelementptr inbounds i8, ptr %_weak, i64 8
  store ptr %_4, ptr %0, align 8
  %_6 = getelementptr inbounds i8, ptr %_3, i64 16
  invoke fastcc void @"_ZN4core3ptr56drop_in_place$LT$std..thread..Packet$LT$$LP$$RP$$GT$$GT$17hc716877c6033c4f4E"(ptr nonnull align 8 %_6)
          to label %bb1 unwind label %bb3

bb3:                                              ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  call fastcc void @"_ZN4core3ptr108drop_in_place$LT$alloc..sync..Weak$LT$std..thread..Packet$LT$$LP$$RP$$GT$$C$$RF$alloc..alloc..Global$GT$$GT$17h5c77b146c4c9bfa5E"(ptr nonnull align 8 %_weak) #27
  br label %bb4

bb1:                                              ; preds = %start
  call fastcc void @"_ZN4core3ptr108drop_in_place$LT$alloc..sync..Weak$LT$std..thread..Packet$LT$$LP$$RP$$GT$$C$$RF$alloc..alloc..Global$GT$$GT$17h5c77b146c4c9bfa5E"(ptr nonnull align 8 %_weak)
  ret void

bb4:                                              ; preds = %bb3
  resume { ptr, i32 } %1
}

; Function Attrs: nonlazybind uwtable
define internal fastcc zeroext i1 @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9is_unique17h89928c48f14e04d5E"(ptr nocapture readonly align 8 %self) unnamed_addr #2 {
start:
  %_10 = load ptr, ptr %self, align 8
  %_13 = getelementptr inbounds i8, ptr %_10, i64 8
  %0 = tail call fastcc { i64, i64 } @_ZN4core4sync6atomic23atomic_compare_exchange17h64c7a0ae03a9dce3E(ptr nonnull %_13, i64 1, i64 -1, i8 2, i8 0)
  %1 = extractvalue { i64, i64 } %0, 0
  %2 = icmp eq i64 %1, 0
  br i1 %2, label %bb1, label %bb3

bb1:                                              ; preds = %start
  %_16 = load ptr, ptr %self, align 8
  %_6 = tail call fastcc i64 @_ZN4core4sync6atomic11atomic_load17hfe4f0bc4fe7882afE(ptr %_16, i8 2)
  %unique = icmp eq i64 %_6, 1
  %_21 = load ptr, ptr %self, align 8
  %_25 = getelementptr inbounds i8, ptr %_21, i64 8
  tail call fastcc void @_ZN4core4sync6atomic12atomic_store17hfd39a06dd645a480E(ptr nonnull %_25, i64 1, i8 1)
  br label %bb3

bb3:                                              ; preds = %bb1, %start
  %storemerge = phi i1 [ %unique, %bb1 ], [ false, %start ]
  ret i1 %storemerge
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc ptr @_ZN5alloc5alloc15exchange_malloc17ha62fdc569756284dE(i64 %size, i64 %align) unnamed_addr #1 {
bb5:
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 48, i64 8) #26
  %0 = tail call fastcc { ptr, i64 } @_ZN5alloc5alloc6Global10alloc_impl17h3d5eb33f65e37171E(ptr nonnull align 1 inttoptr (i64 1 to ptr), i64 8, i64 48, i1 zeroext false)
  %1 = extractvalue { ptr, i64 } %0, 0
  %.not = icmp eq ptr %1, null
  br i1 %.not, label %bb2, label %bb3

bb3:                                              ; preds = %bb5
  ret ptr %1

bb2:                                              ; preds = %bb5
  tail call void @_ZN5alloc5alloc18handle_alloc_error17he572ac0a571405f2E(i64 8, i64 48) #25
  unreachable
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc noalias ptr @_ZN5alloc5alloc5alloc17h3c0d2244622e9f3bE(i64 %0, i64 %1) unnamed_addr #0 {
bb5:
  %2 = load volatile i8, ptr @__rust_no_alloc_shim_is_unstable, align 1
  %_0 = tail call ptr @__rust_alloc(i64 %1, i64 %0) #26
  ret ptr %_0
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc { ptr, i64 } @_ZN5alloc5alloc6Global10alloc_impl17h3d5eb33f65e37171E(ptr nocapture readnone align 1 %self, i64 %0, i64 %1, i1 zeroext %zeroed) unnamed_addr #0 {
bb5:
  %2 = tail call fastcc ptr @_ZN5alloc5alloc5alloc17h3c0d2244622e9f3bE(i64 8, i64 48)
  %3 = icmp eq ptr %2, null
  br i1 %3, label %bb10, label %bb17

bb6:                                              ; preds = %bb17, %bb10
  %4 = phi ptr [ %2, %bb17 ], [ null, %bb10 ]
  %5 = insertvalue { ptr, i64 } poison, ptr %4, 0
  %6 = insertvalue { ptr, i64 } %5, i64 48, 1
  ret { ptr, i64 } %6

bb10:                                             ; preds = %bb5
  br label %bb6

bb17:                                             ; preds = %bb5
  tail call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h897756ce3b35f415E"(ptr nonnull %2) #26
  tail call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h897756ce3b35f415E"(ptr nonnull %2) #26
  br label %bb6
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17he925fc5f757990baE"(ptr nocapture readnone align 1 %self, ptr %ptr, i64 %0, i64 %1) unnamed_addr #0 {
start:
  %2 = icmp eq i64 %1, 0
  br i1 %2, label %bb2, label %bb1

bb2:                                              ; preds = %bb1, %start
  ret void

bb1:                                              ; preds = %start
  tail call void @__rust_dealloc(ptr %ptr, i64 %1, i64 %0) #26
  br label %bb2
}

; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @"_ZN67_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..fmt..Debug$GT$3fmt17h58c385125ddd0a07E"(ptr nocapture readonly align 8 %self, ptr align 8 %f) unnamed_addr #2 {
start:
  %_4.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_4.1 = load ptr, ptr %0, align 8
  %_0 = tail call zeroext i1 @"_ZN82_$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$u20$as$u20$core..fmt..Debug$GT$3fmt17h23541144cd83794cE"(ptr align 1 %_4.0, ptr align 8 %_4.1, ptr align 8 %f)
  ret i1 %_0
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN70_$LT$alloc..vec..Vec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h09d5b03be5ab6e32E"(ptr nocapture readonly align 8 %self) unnamed_addr #2 {
start:
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_5 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 16
  %len = load i64, ptr %1, align 8
  tail call fastcc void @"_ZN4core3ptr164drop_in_place$LT$$u5b$alloc..boxed..Box$LT$dyn$u20$core..ops..function..FnOnce$LT$$LP$$RP$$GT$$u2b$Output$u20$$u3d$$u20$$LP$$RP$$u2b$core..marker..Send$GT$$u5d$$GT$17h0a6bb440c6ae9761E"(ptr align 8 %_5, i64 %len)
  ret void
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN70_$LT$std..thread..Packet$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h0345576fc4f13f73E"(ptr align 8 %self) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_16 = alloca [0 x i8], align 8
  %data = alloca [16 x i8], align 8
  %_14 = alloca [48 x i8], align 8
  %_12 = alloca [8 x i8], align 8
  %_6 = alloca [16 x i8], align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_5 = load i64, ptr %0, align 8
  %1 = icmp eq i64 %_5, 1
  br i1 %1, label %bb2, label %bb3

bb2:                                              ; preds = %start
  %2 = getelementptr inbounds i8, ptr %self, i64 16
  %3 = load ptr, ptr %2, align 8
  %4 = icmp ne ptr %3, null
  %5 = zext i1 %4 to i8
  br label %bb3

bb3:                                              ; preds = %bb2, %start
  %6 = phi i8 [ %5, %bb2 ], [ 0, %start ]
  store ptr %0, ptr %data, align 8
  %7 = call fastcc i32 @__rust_try(ptr nonnull @_ZN3std9panicking3try7do_call17h8c94593b6a64b290E, ptr nonnull %data, ptr nonnull @_ZN3std9panicking3try8do_catch17hc6ff5cd52ec4bf08E), !range !5
  %8 = icmp eq i32 %7, 0
  br i1 %8, label %bb17.thread, label %bb17

bb17.thread:                                      ; preds = %bb3
  store ptr null, ptr %_6, align 8
  br label %bb7

bb17:                                             ; preds = %bb3
  %slot.0 = load ptr, ptr %data, align 8
  %9 = getelementptr inbounds i8, ptr %data, i64 8
  %slot.1 = load ptr, ptr %9, align 8
  store ptr %slot.0, ptr %_6, align 8
  %10 = getelementptr inbounds i8, ptr %_6, i64 8
  store ptr %slot.1, ptr %10, align 8
  %.not = icmp eq ptr %slot.0, null
  br i1 %.not, label %bb7, label %bb4

bb4:                                              ; preds = %bb17
  store ptr @alloc_c0e3aec3f6743dc4f8f81f1ffbf7918f, ptr %_14, align 8
  %11 = getelementptr inbounds i8, ptr %_14, i64 8
  store i64 1, ptr %11, align 8
  %12 = getelementptr inbounds i8, ptr %_14, i64 32
  store ptr null, ptr %12, align 8
  %13 = getelementptr inbounds i8, ptr %_14, i64 16
  store ptr %_16, ptr %13, align 8
  %14 = getelementptr inbounds i8, ptr %_14, i64 24
  store i64 0, ptr %14, align 8
  %15 = invoke fastcc ptr @_ZN3std2io5Write9write_fmt17heb8534a9107a4aeaE(ptr nonnull align 1 %_16, ptr nonnull align 8 %_14)
          to label %bb5 unwind label %bb12

bb7:                                              ; preds = %bb17, %bb17.thread
  call fastcc void @"_ZN4core3ptr130drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$17h2019198db3dcac64E"(ptr nonnull align 8 %_6)
  %16 = load ptr, ptr %self, align 8
  %.not1 = icmp eq ptr %16, null
  br i1 %.not1, label %bb11, label %bb9

bb12:                                             ; preds = %bb6, %bb5, %bb4
  %17 = landingpad { ptr, i32 }
          cleanup
  invoke fastcc void @"_ZN4core3ptr130drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$17h2019198db3dcac64E"(ptr nonnull align 8 %_6) #27
          to label %bb13 unwind label %terminate

bb5:                                              ; preds = %bb4
  store ptr %15, ptr %_12, align 8
  invoke fastcc void @"_ZN4core3ptr81drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..io..error..Error$GT$$GT$17h2b54edf66f866416E"(ptr nonnull align 8 %_12)
          to label %bb6 unwind label %bb12

bb6:                                              ; preds = %bb5
  invoke void @_ZN3std3sys3pal4unix14abort_internal17h25c400c692191a4eE() #25
          to label %unreachable unwind label %bb12

unreachable:                                      ; preds = %bb6
  unreachable

terminate:                                        ; preds = %bb12
  %18 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb13:                                             ; preds = %bb12
  resume { ptr, i32 } %17

bb9:                                              ; preds = %bb7
  %_21 = getelementptr inbounds i8, ptr %16, i64 16
  %_22 = icmp ne i8 %6, 0
  call void @_ZN3std6thread6scoped9ScopeData29decrement_num_running_threads17h6b33e017f48618e1E(ptr nonnull align 8 %_21, i1 zeroext %_22)
  br label %bb11

bb11:                                             ; preds = %bb9, %bb7
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN70_$LT$std..thread..Packet$LT$T$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop28_$u7b$$u7b$closure$u7d$$u7d$17hb4fdd2b48b5b00e1E"(ptr nocapture readonly align 8 %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %_2 = alloca [24 x i8], align 8
  store i64 0, ptr %_2, align 8
  %self = load ptr, ptr %_1, align 8
  invoke fastcc void @"_ZN4core3ptr158drop_in_place$LT$core..option..Option$LT$core..result..Result$LT$$LP$$RP$$C$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$$GT$$GT$17h37a57b6bef66a26aE"(ptr align 8 %self)
          to label %bb1 unwind label %bb2

bb2:                                              ; preds = %start
  %0 = landingpad { ptr, i32 }
          cleanup
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %self, ptr noundef nonnull align 8 dereferenceable(24) %_2, i64 24, i1 false)
  resume { ptr, i32 } %0

bb1:                                              ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(24) %self, ptr noundef nonnull align 8 dereferenceable(24) %_2, i64 24, i1 false)
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h31f085f71b12083aE"(ptr align 8 %self) unnamed_addr #1 {
start:
  %_10 = load ptr, ptr %self, align 8
  %0 = atomicrmw sub ptr %_10, i64 1 release, align 8
  %1 = icmp eq i64 %0, 1
  br i1 %1, label %bb2, label %bb3

bb2:                                              ; preds = %start
  fence acquire
  tail call void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17hba8fde972cc551e1E"(ptr nonnull align 8 %self)
  br label %bb3

bb3:                                              ; preds = %bb2, %start
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h344f3e72efac57afE"(ptr align 8 %self) unnamed_addr #1 {
start:
  %_10 = load ptr, ptr %self, align 8
  %0 = atomicrmw sub ptr %_10, i64 1 release, align 8
  %1 = icmp eq i64 %0, 1
  br i1 %1, label %bb2, label %bb3

bb2:                                              ; preds = %start
  fence acquire
  tail call void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h63040f5f0687bc6aE"(ptr nonnull align 8 %self)
  br label %bb3

bb3:                                              ; preds = %bb2, %start
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h7e61013fd46dfe9fE"(ptr align 8 %self) unnamed_addr #1 {
start:
  %_10 = load ptr, ptr %self, align 8
  %0 = atomicrmw sub ptr %_10, i64 1 release, align 8
  %1 = icmp eq i64 %0, 1
  br i1 %1, label %bb2, label %bb3

bb2:                                              ; preds = %start
  fence acquire
  tail call fastcc void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h749417f2978bbf1bE"(ptr nonnull align 8 %self)
  br label %bb3

bb3:                                              ; preds = %bb2, %start
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN71_$LT$alloc..sync..Arc$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hef35f1cb1c67d64dE"(ptr align 8 %self) unnamed_addr #1 {
start:
  %_10 = load ptr, ptr %self, align 8
  %0 = atomicrmw sub ptr %_10, i64 1 release, align 8
  %1 = icmp eq i64 %0, 1
  br i1 %1, label %bb2, label %bb3

bb2:                                              ; preds = %start
  fence acquire
  tail call fastcc void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17hf6e4b5fc0efee9fcE"(ptr nonnull align 8 %self)
  br label %bb3

bb3:                                              ; preds = %bb2, %start
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h789e83c704d201ceE"(ptr nocapture readonly align 8 %self) unnamed_addr #0 {
bb7:
  %ptr.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %ptr.1 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %2 = load i64, ptr %1, align 8, !invariant.load !6
  %3 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %4 = load i64, ptr %3, align 8, !invariant.load !6
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 %2, i64 %4) #26
  %5 = icmp eq i64 %2, 0
  br i1 %5, label %bb3, label %bb1

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_7 = getelementptr inbounds i8, ptr %self, i64 16
  tail call fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17he925fc5f757990baE"(ptr nonnull align 1 %_7, ptr %ptr.0, i64 %4, i64 %2)
  br label %bb3
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17ha4eb66296ea916daE"(ptr nocapture readonly align 8 %self) unnamed_addr #0 {
bb7:
  %ptr.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %ptr.1 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %2 = load i64, ptr %1, align 8, !invariant.load !6
  %3 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %4 = load i64, ptr %3, align 8, !invariant.load !6
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 %2, i64 %4) #26
  %5 = icmp eq i64 %2, 0
  br i1 %5, label %bb3, label %bb1

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_7 = getelementptr inbounds i8, ptr %self, i64 16
  tail call fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17he925fc5f757990baE"(ptr nonnull align 1 %_7, ptr %ptr.0, i64 %4, i64 %2)
  br label %bb3
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17he24ea6330fa3c515E"(ptr nocapture readonly align 8 %self) unnamed_addr #0 {
bb7:
  %ptr.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %ptr.1 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %2 = load i64, ptr %1, align 8, !invariant.load !6
  %3 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %4 = load i64, ptr %3, align 8, !invariant.load !6
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 %2, i64 %4) #26
  %5 = icmp eq i64 %2, 0
  br i1 %5, label %bb3, label %bb1

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_7 = getelementptr inbounds i8, ptr %self, i64 16
  tail call fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17he925fc5f757990baE"(ptr nonnull align 1 %_7, ptr %ptr.0, i64 %4, i64 %2)
  br label %bb3
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc void @"_ZN72_$LT$alloc..boxed..Box$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17he28216c2f67e1e72E"(ptr nocapture readonly align 8 %self) unnamed_addr #0 {
bb3:
  %ptr = load ptr, ptr %self, align 8
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 24, i64 8) #26
  %_7 = getelementptr inbounds i8, ptr %self, i64 8
  tail call fastcc void @"_ZN63_$LT$alloc..alloc..Global$u20$as$u20$core..alloc..Allocator$GT$10deallocate17he925fc5f757990baE"(ptr nonnull align 1 %_7, ptr %ptr, i64 8, i64 24)
  ret void
}

; Function Attrs: nounwind nonlazybind uwtable
define internal fastcc void @"_ZN72_$LT$alloc..sync..Weak$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17h03dd31d7779be0b1E"(ptr nocapture readonly align 8 %self) unnamed_addr #6 {
start:
  %self1 = load ptr, ptr %self, align 8
  %_16 = icmp eq ptr %self1, inttoptr (i64 -1 to ptr)
  br i1 %_16, label %bb5, label %bb7

bb7:                                              ; preds = %start
  %_20 = getelementptr inbounds i8, ptr %self1, i64 8
  %0 = atomicrmw sub ptr %_20, i64 1 release, align 8
  %1 = icmp eq i64 %0, 1
  br i1 %1, label %bb13, label %bb5

bb13:                                             ; preds = %bb7
  fence acquire
  %_8 = getelementptr inbounds i8, ptr %self, i64 8
  %self3 = load ptr, ptr %self, align 8
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 48, i64 8) #26
  tail call fastcc void @"_ZN48_$LT$$RF$A$u20$as$u20$core..alloc..Allocator$GT$10deallocate17h51a04f32cba77434E"(ptr nonnull align 8 %_8, ptr %self3, i64 8, i64 48)
  br label %bb5

bb5:                                              ; preds = %bb13, %bb7, %start
  ret void
}

; Function Attrs: nounwind nonlazybind uwtable
define internal fastcc void @"_ZN72_$LT$alloc..sync..Weak$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hd5da34e8ffdd3ff7E"(ptr nocapture readonly align 8 %self) unnamed_addr #6 {
start:
  %self1 = load ptr, ptr %self, align 8
  %_16 = icmp eq ptr %self1, inttoptr (i64 -1 to ptr)
  br i1 %_16, label %bb5, label %bb7

bb7:                                              ; preds = %start
  %_20 = getelementptr inbounds i8, ptr %self1, i64 8
  %0 = atomicrmw sub ptr %_20, i64 1 release, align 8
  %1 = icmp eq i64 %0, 1
  br i1 %1, label %bb13, label %bb5

bb13:                                             ; preds = %bb7
  fence acquire
  %_8 = getelementptr inbounds i8, ptr %self, i64 8
  %self3 = load ptr, ptr %self, align 8
  tail call fastcc void @_ZN4core5alloc6layout6Layout25from_size_align_unchecked18precondition_check17hd7d4d4909619002dE(i64 40, i64 8) #26
  tail call fastcc void @"_ZN48_$LT$$RF$A$u20$as$u20$core..alloc..Allocator$GT$10deallocate17h51a04f32cba77434E"(ptr nonnull align 8 %_8, ptr %self3, i64 8, i64 40)
  br label %bb5

bb5:                                              ; preds = %bb13, %bb7, %start
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc zeroext i1 @"_ZN75_$LT$$RF$mut$u20$W$u20$as$u20$core..fmt..Write..write_fmt..SpecWriteFmt$GT$14spec_write_fmt17h562ecfdf267864aeE"(ptr align 8 %self, ptr nocapture readonly align 8 %args) unnamed_addr #1 {
start:
  %0 = alloca [48 x i8], align 8
  %_12.0 = load ptr, ptr %args, align 8
  %1 = getelementptr inbounds i8, ptr %args, i64 8
  %_12.1 = load i64, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %args, i64 24
  %_13.1 = load i64, ptr %2, align 8
  switch i64 %_12.1, label %bb9 [
    i64 0, label %bb10
    i64 1, label %bb12
  ]

bb10:                                             ; preds = %start
  %3 = icmp eq i64 %_13.1, 0
  br i1 %3, label %bb14, label %bb9

bb14:                                             ; preds = %bb10
  br label %bb8

bb9:                                              ; preds = %bb12, %bb10, %start
  br label %bb8

bb8:                                              ; preds = %bb13, %bb9, %bb14
  %4 = phi i64 [ %_19.1, %bb13 ], [ undef, %bb9 ], [ 0, %bb14 ]
  %5 = phi ptr [ %_19.0, %bb13 ], [ null, %bb9 ], [ inttoptr (i64 1 to ptr), %bb14 ]
  %6 = icmp ne ptr %5, null
  %7 = tail call i1 @llvm.is.constant.i1(i1 %6)
  br i1 %7, label %bb6, label %bb2

bb12:                                             ; preds = %start
  %8 = icmp eq i64 %_13.1, 0
  br i1 %8, label %bb13, label %bb9

bb13:                                             ; preds = %bb12
  %_19.0 = load ptr, ptr %_12.0, align 8
  %9 = getelementptr inbounds i8, ptr %_12.0, i64 8
  %_19.1 = load i64, ptr %9, align 8
  br label %bb8

bb6:                                              ; preds = %bb8
  %.not = icmp eq ptr %5, null
  br i1 %.not, label %bb2, label %bb1

bb2:                                              ; preds = %bb6, %bb8
  call void @llvm.memcpy.p0.p0.i64(ptr noundef nonnull align 8 dereferenceable(48) %0, ptr noundef nonnull align 8 dereferenceable(48) %args, i64 48, i1 false)
  %10 = call zeroext i1 @_ZN4core3fmt5write17h5af61a909e3ec64dE(ptr align 1 %self, ptr nonnull align 8 @vtable.0, ptr nonnull align 8 %0)
  br label %bb4

bb1:                                              ; preds = %bb6
  %11 = tail call zeroext i1 @"_ZN80_$LT$std..io..Write..write_fmt..Adapter$LT$T$GT$$u20$as$u20$core..fmt..Write$GT$9write_str17h78fc1186f9ea9958E"(ptr align 8 %self, ptr nonnull align 1 %5, i64 %4)
  br label %bb4

bb4:                                              ; preds = %bb1, %bb2
  %storemerge.in = phi i1 [ %10, %bb2 ], [ %11, %bb1 ]
  ret i1 %storemerge.in
}

; Function Attrs: nonlazybind uwtable
define internal fastcc void @"_ZN77_$LT$alloc..raw_vec..RawVec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hb3bc9446545e7c46E"(ptr align 8 %self) unnamed_addr #2 {
start:
  tail call void @"_ZN5alloc7raw_vec20RawVecInner$LT$A$GT$10deallocate17h269bda164a04af23E"(ptr align 8 %self, i64 8, i64 16)
  ret void
}

; Function Attrs: inlinehint nonlazybind uwtable
define internal fastcc void @"_ZN78_$LT$std..io..error..repr_bitpacked..Repr$u20$as$u20$core..ops..drop..Drop$GT$4drop17h616977a1b00fd71fE"(ptr nocapture readonly align 8 %self) unnamed_addr #1 {
start:
  %_2 = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
  call fastcc void @_ZN3std2io5error14repr_bitpacked11decode_repr17h16c11e3bb5e4aa29E(ptr nonnull sret([16 x i8]) align 8 %_2, ptr %_3)
  call fastcc void @"_ZN4core3ptr101drop_in_place$LT$std..io..error..ErrorData$LT$alloc..boxed..Box$LT$std..io..error..Custom$GT$$GT$$GT$17h23c4518f800fca90E"(ptr nonnull align 8 %_2)
  ret void
}

; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal fastcc align 8 ptr @"_ZN78_$LT$std..io..error..repr_bitpacked..Repr$u20$as$u20$core..ops..drop..Drop$GT$4drop28_$u7b$$u7b$closure$u7d$$u7d$17h298baa15050563e1E"(ptr returned %p) unnamed_addr #0 {
bb3:
  tail call fastcc void @"_ZN4core3ptr8non_null16NonNull$LT$T$GT$13new_unchecked18precondition_check17h897756ce3b35f415E"(ptr %p) #26
  ret ptr %p
}

; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @"_ZN80_$LT$std..io..Write..write_fmt..Adapter$LT$T$GT$$u20$as$u20$core..fmt..Write$GT$9write_str17h78fc1186f9ea9958E"(ptr nocapture align 8 %self, ptr align 1 %s.0, i64 %s.1) unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %_8 = load ptr, ptr %self, align 8
  %0 = tail call fastcc ptr @_ZN3std2io5Write9write_all17h0c967dff4aa58e63E(ptr align 1 %_8, ptr align 1 %s.0, i64 %s.1)
  %1 = icmp ne ptr %0, null
  br i1 %1, label %bb3, label %bb7

bb3:                                              ; preds = %start
  %2 = getelementptr inbounds i8, ptr %self, i64 8
  invoke fastcc void @"_ZN4core3ptr81drop_in_place$LT$core..result..Result$LT$$LP$$RP$$C$std..io..error..Error$GT$$GT$17h2b54edf66f866416E"(ptr nonnull align 8 %2)
          to label %bb5 unwind label %bb6

bb7:                                              ; preds = %bb5, %start
  ret i1 %1

bb6:                                              ; preds = %bb3
  %3 = landingpad { ptr, i32 }
          cleanup
  store ptr %0, ptr %2, align 8
  resume { ptr, i32 } %3

bb5:                                              ; preds = %bb3
  store ptr %0, ptr %2, align 8
  br label %bb7
}

; Function Attrs: nonlazybind uwtable
define internal void @_ZN6thread4main17h77d5a95d34711380E() unnamed_addr #2 personality ptr @rust_eh_personality {
start:
  %e.i = alloca [16 x i8], align 8
  %t1 = alloca [24 x i8], align 8
  call fastcc void @_ZN3std6thread5spawn17h4be0159e72d5f250E(ptr nonnull sret([24 x i8]) align 8 %t1)
  %0 = call fastcc { ptr, ptr } @"_ZN3std6thread19JoinHandle$LT$T$GT$4join17h53fd9b17ba01a95cE"(ptr nonnull align 8 %t1)
  %_3.0 = extractvalue { ptr, ptr } %0, 0
  %1 = icmp eq ptr %_3.0, null
  br i1 %1, label %"_ZN4core6result19Result$LT$T$C$E$GT$6unwrap17h33da8f6008e4ded4E.exit", label %bb2.i

bb2.i:                                            ; preds = %start
  %_3.1 = extractvalue { ptr, ptr } %0, 1
  store ptr %_3.0, ptr %e.i, align 8
  %2 = getelementptr inbounds i8, ptr %e.i, i64 8
  store ptr %_3.1, ptr %2, align 8
  invoke void @_ZN4core6result13unwrap_failed17h3ff7104a9ace307aE(ptr nonnull align 1 @alloc_00ae4b301f7fab8ac9617c03fcbd7274, i64 43, ptr nonnull align 1 %e.i, ptr nonnull align 8 @vtable.4, ptr nonnull align 8 @alloc_58d57e4a7b7614a749905c0ec18523da) #25
          to label %unreachable.i unwind label %cleanup.i

cleanup.i:                                        ; preds = %bb2.i
  %3 = landingpad { ptr, i32 }
          cleanup
  invoke void @"_ZN4core3ptr91drop_in_place$LT$alloc..boxed..Box$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$GT$$GT$17h0f56da129201f3ceE"(ptr nonnull align 8 %e.i) #27
          to label %bb5.i unwind label %terminate.i

unreachable.i:                                    ; preds = %bb2.i
  unreachable

terminate.i:                                      ; preds = %cleanup.i
  %4 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
  call void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() #28
  unreachable

bb5.i:                                            ; preds = %cleanup.i
  resume { ptr, i32 } %3

"_ZN4core6result19Result$LT$T$C$E$GT$6unwrap17h33da8f6008e4ded4E.exit": ; preds = %start
  ret void
}

; Function Attrs: cold noinline noreturn nounwind nonlazybind uwtable
declare void @_ZN4core9panicking14panic_nounwind17hbbbf5b15de703440E(ptr align 1, i64) unnamed_addr #10

; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core5slice5index26slice_start_index_len_fail17hff7a9cb2afd02ea3E(i64, i64, ptr align 8) unnamed_addr #11

; Function Attrs: nocallback nofree nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias nocapture writeonly, ptr noalias nocapture readonly, i64, i1 immarg) #12

; Function Attrs: nounwind nonlazybind uwtable
declare i32 @rust_eh_personality(i32, i32, i64, ptr, ptr) unnamed_addr #6

; Function Attrs: nonlazybind uwtable
declare { i64, ptr } @"_ZN69_$LT$std..sys..pal..unix..stdio..Stderr$u20$as$u20$std..io..Write$GT$5write17hb57121c90ff8fb05E"(ptr align 1, ptr align 1, i64) unnamed_addr #2

; Function Attrs: cold minsize noinline noreturn nounwind nonlazybind optsize uwtable
declare void @_ZN4core9panicking16panic_in_cleanup17h7e5529b9cf989fd4E() unnamed_addr #13

; Function Attrs: nonlazybind uwtable
declare zeroext i1 @_ZN4core3fmt5write17h5af61a909e3ec64dE(ptr align 1, ptr align 8, ptr align 8) unnamed_addr #2

; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core9panicking9panic_fmt17h5764ee7030b7a73dE(ptr align 8, ptr align 8) unnamed_addr #11

; Function Attrs: nonlazybind uwtable
declare i64 @_ZN3std2rt19lang_start_internal17h15895544e2012228E(ptr align 1, ptr align 8, i64, ptr, i8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std3env7_var_os17hdbaf84f7fd796c40E(ptr sret([24 x i8]) align 8, ptr align 1, i64) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std3sys3pal4unix6thread6Thread4join17h2c75ad475615760aE(i64) unnamed_addr #2

; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core6option13unwrap_failed17hb62b1ad0e5e99b27E(ptr align 8) unnamed_addr #11

; Function Attrs: nonlazybind uwtable
declare i64 @_ZN3std6thread8ThreadId3new17h7003da286394862eE() unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare ptr @_ZN3std6thread6Thread3new17hdbb763b882006a55E(i64, ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread9spawnhook15run_spawn_hooks17h37121d6070a20e5bE(ptr sret([32 x i8]) align 8, ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread6scoped9ScopeData29increment_num_running_threads17h09fed5621c7665b6E(ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare { i64, ptr } @_ZN3std3sys3pal4unix6thread6Thread3new17h14599304eded2348E(i64, ptr align 1, ptr align 8) unnamed_addr #14

; Function Attrs: cold noreturn nounwind memory(inaccessiblemem: write)
declare void @llvm.trap() #15

; Function Attrs: nonlazybind uwtable
declare ptr @_ZN3std6thread7current11set_current17h8271487b37713e2cE(ptr) unnamed_addr #2

; Function Attrs: noreturn nonlazybind uwtable
declare void @_ZN3std3sys3pal4unix14abort_internal17h25c400c692191a4eE() unnamed_addr #16

; Function Attrs: nonlazybind uwtable
declare { ptr, i64 } @_ZN3std6thread6Thread5cname17hca32b5d6c9df10e2E(ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std3sys3pal4unix6thread6Thread8set_name17hce1fbddfa3b983c8E(ptr align 1, i64) unnamed_addr #2

; Function Attrs: nonlazybind
define internal fastcc i32 @__rust_try(ptr nocapture readonly %0, ptr %1, ptr nocapture readonly %2) unnamed_addr #17 personality ptr @rust_eh_personality {
entry-block:
  invoke void %0(ptr %1)
          to label %common.ret unwind label %catch, !callees !7

common.ret:                                       ; preds = %catch, %entry-block
  %common.ret.op = phi i32 [ 1, %catch ], [ 0, %entry-block ]
  ret i32 %common.ret.op

catch:                                            ; preds = %entry-block
  %3 = landingpad { ptr, i32 }
          catch ptr null
  %4 = extractvalue { ptr, i32 } %3, 0
  tail call void %2(ptr %1, ptr %4), !callees !8
  br label %common.ret
}

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std3sys6os_str5bytes5Slice6to_str17hdd431c78496aee09E(ptr sret([24 x i8]) align 8, ptr align 1, i64) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread9spawnhook15ChildSpawnHooks3run17h425aef56fe9844afE(ptr align 8) unnamed_addr #2

; Function Attrs: cold minsize nonlazybind optsize uwtable
declare { ptr, ptr } @_ZN3std9panicking3try7cleanup17h500d8d6106d9439cE(ptr) unnamed_addr #18

; Function Attrs: cold minsize noinline noreturn nounwind nonlazybind optsize uwtable
declare void @_ZN4core9panicking19panic_cannot_unwind17h8c0d27499c4c90faE() unnamed_addr #13

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare { i64, i1 } @llvm.umul.with.overflow.i64(i64, i64) #19

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare { i64, i1 } @llvm.uadd.with.overflow.i64(i64, i64) #19

; Function Attrs: nonlazybind uwtable
declare void @"_ZN70_$LT$alloc..vec..Vec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hdafbdf76617cbe5cE"(ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @"_ZN77_$LT$alloc..raw_vec..RawVec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17ha3d01cf7b1872167E"(ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @"_ZN76_$LT$std..thread..spawnhook..SpawnHooks$u20$as$u20$core..ops..drop..Drop$GT$4drop17h773d104eda8c2034E"(ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare zeroext i1 @_ZN4core5alloc6layout6Layout19is_size_align_valid17h8c78d244ad032eaaE(i64, i64) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN58_$LT$std..io..error..Error$u20$as$u20$core..fmt..Debug$GT$3fmt17hc13b853b31805fe6E"(ptr align 8, ptr align 8) unnamed_addr #2

; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core6result13unwrap_failed17h3ff7104a9ace307aE(ptr align 1, i64, ptr align 1, ptr align 8, ptr align 8) unnamed_addr #11

; Function Attrs: cold minsize noreturn nonlazybind optsize uwtable
declare void @_ZN5alloc5alloc18handle_alloc_error17he572ac0a571405f2E(i64, i64) unnamed_addr #20

; Function Attrs: nounwind nonlazybind allockind("alloc,uninitialized,aligned") allocsize(0) uwtable
declare noalias ptr @__rust_alloc(i64, i64 allocalign) unnamed_addr #21

; Function Attrs: nounwind nonlazybind allockind("free") uwtable
declare void @__rust_dealloc(ptr allocptr, i64, i64) unnamed_addr #22

; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN82_$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$u20$as$u20$core..fmt..Debug$GT$3fmt17h23541144cd83794cE"(ptr align 1, ptr align 8, ptr align 8) unnamed_addr #2

; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread6scoped9ScopeData29decrement_num_running_threads17h6b33e017f48618e1E(ptr align 8, i1 zeroext) unnamed_addr #2

; Function Attrs: noinline nonlazybind uwtable
declare void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17hba8fde972cc551e1E"(ptr align 8) unnamed_addr #4

; Function Attrs: noinline nonlazybind uwtable
declare void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h63040f5f0687bc6aE"(ptr align 8) unnamed_addr #4

; Function Attrs: convergent nocallback nofree nosync nounwind willreturn memory(none)
declare i1 @llvm.is.constant.i1(i1) #23

; Function Attrs: nonlazybind uwtable
declare void @"_ZN5alloc7raw_vec20RawVecInner$LT$A$GT$10deallocate17h269bda164a04af23E"(ptr align 8, i64, i64) unnamed_addr #2

; Function Attrs: nonlazybind
define i32 @main(i32 %0, ptr %1) unnamed_addr #17 {
top:
  %2 = sext i32 %0 to i64
  %3 = tail call i64 @_ZN3std2rt10lang_start17h86bf9a2bb16d62ccE(ptr nonnull @_ZN6thread4main17h77d5a95d34711380E, i64 %2, ptr %1, i8 0)
  %4 = trunc i64 %3 to i32
  ret i32 %4
}

attributes #0 = { inlinehint nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #1 = { inlinehint nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #2 = { nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #3 = { inlinehint mustprogress nofree norecurse nosync nounwind nonlazybind willreturn memory(none) uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #4 = { noinline nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #5 = { inlinehint nofree nosync nounwind nonlazybind memory(read, argmem: readwrite, inaccessiblemem: none) uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #6 = { nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #7 = { inlinehint noreturn nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #8 = { inlinehint mustprogress nofree norecurse nounwind nonlazybind willreturn memory(argmem: readwrite) uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #9 = { inlinehint mustprogress nofree norecurse nosync nounwind nonlazybind willreturn memory(argmem: read) uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #10 = { cold noinline noreturn nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #11 = { cold noinline noreturn nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #12 = { nocallback nofree nounwind willreturn memory(argmem: readwrite) }
attributes #13 = { cold minsize noinline noreturn nounwind nonlazybind optsize uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #14 = { nonlazybind uwtable "THREAD_CREATE" "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #15 = { cold noreturn nounwind memory(inaccessiblemem: write) }
attributes #16 = { noreturn nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #17 = { nonlazybind "target-cpu"="x86-64" }
attributes #18 = { cold minsize nonlazybind optsize uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #19 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #20 = { cold minsize noreturn nonlazybind optsize uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #21 = { nounwind nonlazybind allockind("alloc,uninitialized,aligned") allocsize(0) uwtable "alloc-family"="__rust_alloc" "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #22 = { nounwind nonlazybind allockind("free") uwtable "alloc-family"="__rust_alloc" "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #23 = { convergent nocallback nofree nosync nounwind willreturn memory(none) }
attributes #24 = { noreturn nounwind }
attributes #25 = { noreturn }
attributes #26 = { nounwind }
attributes #27 = { cold }
attributes #28 = { cold noreturn nounwind }

!llvm.module.flags = !{!0, !1, !2}
!llvm.ident = !{!3}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 2, !"RtLibUseGOT", i32 1}
!3 = !{!"rustc version 1.86.0 (05f9846f8 2025-03-31)"}
!4 = !{i64 18098197620608020}
!5 = !{i32 0, i32 2}
!6 = !{}
!7 = !{ptr @_ZN3std9panicking3try7do_call17h8c94593b6a64b290E, ptr @_ZN3std9panicking3try7do_call17hf55a4c458e1d09b8E}
!8 = !{ptr @_ZN3std9panicking3try8do_catch17hc6ff5cd52ec4bf08E, ptr @_ZN3std9panicking3try8do_catch17hfa034ed78772488fE}
