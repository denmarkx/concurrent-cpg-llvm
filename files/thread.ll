; ModuleID = 'thread.1743ec4b755b0cee-cgu.0'
source_filename = "thread.1743ec4b755b0cee-cgu.0"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%"core::sync::atomic::AtomicUsize" = type { i64 }
%"alloc::boxed::Box<dyn core::ops::function::FnOnce() + core::marker::Send>" = type { %"core::ptr::unique::Unique<dyn core::ops::function::FnOnce() + core::marker::Send>", %"alloc::alloc::Global" }
%"core::ptr::unique::Unique<dyn core::ops::function::FnOnce() + core::marker::Send>" = type { %"core::ptr::non_null::NonNull<dyn core::ops::function::FnOnce() + core::marker::Send>", %"core::marker::PhantomData<dyn core::ops::function::FnOnce() + core::marker::Send>" }
%"core::ptr::non_null::NonNull<dyn core::ops::function::FnOnce() + core::marker::Send>" = type { { ptr, ptr } }
%"core::marker::PhantomData<dyn core::ops::function::FnOnce() + core::marker::Send>" = type {}
%"alloc::alloc::Global" = type {}
%"core::fmt::rt::Argument<'_>" = type { %"core::fmt::rt::ArgumentType<'_>" }
%"core::fmt::rt::ArgumentType<'_>" = type { ptr, [1 x i64] }

@vtable.0 = private unnamed_addr constant <{ ptr, [16 x i8], ptr, ptr, ptr }> <{ ptr @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtBN_3sys5stdio4unix6StderrEECs1ZQ7WksYxcw_6thread, [16 x i8] c"\10\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @_RNvXNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmtINtB2_7AdapterNtNtNtNtB6_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write9write_strCs1ZQ7WksYxcw_6thread, ptr @_RNvYINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtB9_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write10write_charCs1ZQ7WksYxcw_6thread, ptr @_RNvYINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtB9_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write9write_fmtCs1ZQ7WksYxcw_6thread }>, align 8
@alloc_a439077caaee6bab9af745f1531d72a4 = private unnamed_addr constant [86 x i8] c"a formatting trait implementation returned an error when the underlying stream did not", align 1
@alloc_c0467cb26a6851be5c0f7c9585fd6770 = private unnamed_addr constant [74 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/std/src/io/mod.rs\00", align 1
@alloc_c82485b81b33571158e0007ce62b70cf = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_c0467cb26a6851be5c0f7c9585fd6770, [16 x i8] c"I\00\00\00\00\00\00\00\88\02\00\00\11\00\00\00" }>, align 8
@vtable.1 = private unnamed_addr constant <{ [24 x i8], ptr, ptr, ptr }> <{ [24 x i8] c"\00\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @_RNSNvYNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0INtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_once6vtableCs1ZQ7WksYxcw_6thread, ptr @_RNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0Cs1ZQ7WksYxcw_6thread, ptr @_RNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0Cs1ZQ7WksYxcw_6thread }>, align 8
@anon.bb1184291e2227056541f41645732bac.0 = private unnamed_addr constant <{ [8 x i8], [8 x i8] }> <{ [8 x i8] zeroinitializer, [8 x i8] undef }>, align 8
@alloc_e3605bf48dd8479a638909176cc37fce = private unnamed_addr constant [22 x i8] c"failed to spawn thread", align 1
@alloc_6701ab9441fc0859e757c8620f7f55cb = private unnamed_addr constant [84 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/std/src/thread/functions.rs\00", align 1
@alloc_c5a85b368b01ca69818e4327bdc9b4aa = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_6701ab9441fc0859e757c8620f7f55cb, [16 x i8] c"S\00\00\00\00\00\00\00\83\00\00\00\1D\00\00\00" }>, align 8
@vtable.2 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0EB1J_, [16 x i8] c"0\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @_RNSNvYNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0INtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_once6vtableB17_ }>, align 8
@alloc_9cb81a6399061474d62b21ccf7a92e17 = private unnamed_addr constant [79 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/ptr/unique.rs\00", align 1
@alloc_f3e0677e290b352e2bbf29c71c865d8b = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_9cb81a6399061474d62b21ccf7a92e17, [16 x i8] c"N\00\00\00\00\00\00\00Y\00\00\00$\00\00\00" }>, align 8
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
@alloc_84f7b2a5591385b47dfb385b63c0500e = private unnamed_addr constant [91 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/std/src/io/error/repr_bitpacked.rs\00", align 1
@alloc_81406bd1d369de0aa08679b6b63c1558 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_84f7b2a5591385b47dfb385b63c0500e, [16 x i8] c"Z\00\00\00\00\00\00\00\08\01\00\00\1A\00\00\00" }>, align 8
@alloc_a500d906b91607583596fa15e63c2ada = private unnamed_addr constant [40 x i8] c"internal error: entered unreachable code", align 1
@alloc_7118ff5c29e47d2e0ded10cdb2c49d29 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_84f7b2a5591385b47dfb385b63c0500e, [16 x i8] c"Z\00\00\00\00\00\00\00\19\01\00\00\0D\00\00\00" }>, align 8
@"_ZN3std6thread9lifecycle15spawn_unchecked28_$u7b$$u7b$closure$u7d$$u7d$3MIN17h6917710d48f96506E" = external global %"core::sync::atomic::AtomicUsize"
@alloc_7a0078e56453c84a4274ce689b2bb39a = private unnamed_addr constant [14 x i8] c"RUST_MIN_STACK", align 1
@alloc_d33fb136a97b7483c22abcf7d03040ff = private unnamed_addr constant [77 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/alloc/src/vec/mod.rs\00", align 1
@alloc_13855f8a42a7877d38037b73dd5bb091 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_d33fb136a97b7483c22abcf7d03040ff, [16 x i8] c"L\00\00\00\00\00\00\00?\06\00\00\12\00\00\00" }>, align 8
@vtable.3 = private unnamed_addr constant <{ [24 x i8], ptr }> <{ [24 x i8] c"\00\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @_RNvXs1g_NtCslH02haMvknO_4core3fmtRINtNtCshQKOepsJxml_5alloc4sync3ArclENtB6_5Debug3fmtCs1ZQ7WksYxcw_6thread }>, align 8
@alloc_4e41000f66def93ffa670c20519e7e48 = private unnamed_addr constant [29 x i8] c"\14[thread.rs:7:9] x = \C1 \00\80`\01\0A\00", align 1
@alloc_fa08dda43ba600d32306398c5efdff64 = private unnamed_addr constant [10 x i8] c"thread.rs\00", align 1
@alloc_0a89b346ac3e01952ed8b81f69b4ed5d = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_fa08dda43ba600d32306398c5efdff64, [16 x i8] c"\09\00\00\00\00\00\00\00\09\00\00\00\13\00\00\00" }>, align 8
@alloc_3c10d07aaf1acec7ae34910d88c68827 = private unnamed_addr constant [81 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/ptr/non_null.rs\00", align 1
@alloc_83e24cd34ddc112099fb30d06ec7ddc6 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_3c10d07aaf1acec7ae34910d88c68827, [16 x i8] c"P\00\00\00\00\00\00\00\8E\05\00\00\12\00\00\00" }>, align 8
@alloc_0d888cb02b73915492fe13f33187a5e6 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_3c10d07aaf1acec7ae34910d88c68827, [16 x i8] c"P\00\00\00\00\00\00\00\11\01\00\00\1B\00\00\00" }>, align 8
@vtable.4 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorECs1ZQ7WksYxcw_6thread, [16 x i8] c"\08\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @"_ZN58_$LT$std..io..error..Error$u20$as$u20$core..fmt..Debug$GT$3fmt17hc82eaafd95b21bb2E" }>, align 8
@vtable.5 = private unnamed_addr constant <{ ptr, [16 x i8], ptr }> <{ ptr @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread, [16 x i8] c"\10\00\00\00\00\00\00\00\08\00\00\00\00\00\00\00", ptr @_RNvXsn_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core3any3AnyNtNtBM_6marker4SendEL_ENtNtBM_3fmt5Debug3fmtCs1ZQ7WksYxcw_6thread }>, align 8
@alloc_00ae4b301f7fab8ac9617c03fcbd7274 = private unnamed_addr constant [43 x i8] c"called `Result::unwrap()` on an `Err` value", align 1
@alloc_fad0cd83b7d1858a846a172eb260e593 = private unnamed_addr constant [42 x i8] c"is_aligned_to: align is not a power-of-two", align 1
@alloc_b81285733bc2d8500583ac3559c2142a = private unnamed_addr constant [82 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/ptr/const_ptr.rs\00", align 1
@alloc_c0d80893222bad7204b632d992bd1b1c = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_b81285733bc2d8500583ac3559c2142a, [16 x i8] c"Q\00\00\00\00\00\00\00^\05\00\00\0D\00\00\00" }>, align 8
@alloc_78b6a49e36fe808e0ef950c2feb9fafc = private unnamed_addr constant [71 x i8] c"to_digit: invalid radix -- radix must be in the range 2 to 36 inclusive", align 1
@alloc_1538cda768f613ddfc48af11e241cf21 = private unnamed_addr constant [81 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/char/methods.rs\00", align 1
@alloc_8a77ab6b9cde06750ff27d8fc59b8cee = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_1538cda768f613ddfc48af11e241cf21, [16 x i8] c"P\00\00\00\00\00\00\00\93\01\00\00\09\00\00\00" }>, align 8
@anon.bb1184291e2227056541f41645732bac.1 = private unnamed_addr constant <{ [4 x i8], [4 x i8] }> <{ [4 x i8] zeroinitializer, [4 x i8] undef }>, align 4
@alloc_987f9181f01088182face37be6d0a1cd = private unnamed_addr constant [41 x i8] c"threads should not terminate unexpectedly", align 1
@alloc_483b3ac58c5eb81ded03ab2af40a7bad = private unnamed_addr constant [84 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/std/src/thread/lifecycle.rs\00", align 1
@alloc_3a28cdb53e4436609624872b11ce6677 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_483b3ac58c5eb81ded03ab2af40a7bad, [16 x i8] c"S\00\00\00\00\00\00\00\F3\00\00\00\0E\00\00\00" }>, align 8
@alloc_92414da5971243b5d14ea77aefab1338 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_483b3ac58c5eb81ded03ab2af40a7bad, [16 x i8] c"S\00\00\00\00\00\00\00\F7\00\00\00\0E\00\00\00" }>, align 8
@alloc_e2190236d8f702f4f0260875a9c1daf4 = private unnamed_addr constant [76 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/fmt/mod.rs\00", align 1
@alloc_b7187b027e7e7f02d437eb79bad07472 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_e2190236d8f702f4f0260875a9c1daf4, [16 x i8] c"K\00\00\00\00\00\00\00q\03\00\00*\00\00\00" }>, align 8
@alloc_e9b4816762db446aaa2960f8573aa101 = private unnamed_addr constant [76 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/num/mod.rs\00", align 1
@alloc_e47147e3e821e7b67e6e282bce2e2cf5 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_e9b4816762db446aaa2960f8573aa101, [16 x i8] c"K\00\00\00\00\00\00\00\83\06\00\00\01\00\00\00" }>, align 8
@alloc_51818eeb3ef2d0605a9573310f07fb44 = private unnamed_addr constant [75 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/alloc/src/alloc.rs\00", align 1
@alloc_3bbdea8d157d20efad4ca5c7a5233d29 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_51818eeb3ef2d0605a9573310f07fb44, [16 x i8] c"J\00\00\00\00\00\00\00_\01\00\00\1B\00\00\00" }>, align 8
@alloc_76f0f77d4c038b1fb723da74e918f58f = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_1538cda768f613ddfc48af11e241cf21, [16 x i8] c"P\00\00\00\00\00\00\00a\07\00\00\0E\00\00\00" }>, align 8
@alloc_b528e8a3045478103eaf8061bf72a7d4 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_1538cda768f613ddfc48af11e241cf21, [16 x i8] c"P\00\00\00\00\00\00\00T\07\00\00\09\00\00\00" }>, align 8
@alloc_929e9b2e7b7429614ca4fc017efff666 = private unnamed_addr constant [41 x i8] c"there is no such thing as a relaxed fence", align 1
@alloc_db6ba8540f6d66fba070518cf8424124 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_f0889a7f9d30a79b1d0f26b286cf0d9b, [16 x i8] c"O\00\00\00\00\00\00\00\90\11\00\00\18\00\00\00" }>, align 8
@alloc_1be5ea12ba708d9a11b6e93a7d387a75 = private unnamed_addr constant [281 x i8] c"unsafe precondition(s) violated: Layout::from_size_align_unchecked requires that align is a power of 2 and the rounded-up allocation size does not exceed isize::MAX\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@alloc_560a59ed819b9d9a5841f6e731c4c8e5 = private unnamed_addr constant [210 x i8] c"unsafe precondition(s) violated: NonNull::new_unchecked requires that the pointer is non-null\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@alloc_75fb06c2453febd814e73f5f2e72ae38 = private unnamed_addr constant [199 x i8] c"unsafe precondition(s) violated: hint::unreachable_unchecked must never be reached\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@alloc_d8d76d65bc34b87872343ec1dc0fdfaa = private unnamed_addr constant [78 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/ub_checks.rs\00", align 1
@alloc_426d474d4431bfbc9d028e6c12bf917c = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_d8d76d65bc34b87872343ec1dc0fdfaa, [16 x i8] c"M\00\00\00\00\00\00\00\95\00\00\006\00\00\00" }>, align 8
@alloc_a28e8c8fd5088943a8b5d44af697ff83 = private unnamed_addr constant [279 x i8] c"unsafe precondition(s) violated: slice::from_raw_parts requires the pointer to be aligned and non-null, and the total size of the slice not to exceed `isize::MAX`\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@alloc_5c1a2f972552229672fc942406cfc298 = private unnamed_addr constant [283 x i8] c"unsafe precondition(s) violated: slice::from_raw_parts_mut requires the pointer to be aligned and non-null, and the total size of the slice not to exceed `isize::MAX`\0A\0AThis indicates a bug in the program. This Undefined Behavior check is optional, and cannot be relied on for safety.", align 1
@alloc_58f213f5b48e0bea76ba0b429606a6b5 = private unnamed_addr constant [62 x i8] c"fatal runtime error: thread result panicked on drop, aborting\0A", align 1
@alloc_b3df3a545283e1c103669c0f450a310a = private unnamed_addr constant [81 x i8] c"/rustc/254b59607d4417e9dffbc307138ae5c86280fe4c/library/core/src/alloc/layout.rs\00", align 1
@alloc_871683adb80b56bbf08e28db80245617 = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_b3df3a545283e1c103669c0f450a310a, [16 x i8] c"P\00\00\00\00\00\00\00\D2\00\00\00\12\00\00\00" }>, align 8
@alloc_8d68fcbc011419193bd208f22e2789d1 = private unnamed_addr constant [28 x i8] c"failed to write whole buffer", align 1
@alloc_0c6bd0c1dc63d8d7fb1eb0c800f5dec2 = private unnamed_addr constant <{ ptr, [9 x i8], [7 x i8] }> <{ ptr @alloc_8d68fcbc011419193bd208f22e2789d1, [9 x i8] c"\1C\00\00\00\00\00\00\00\17", [7 x i8] undef }>, align 8
@alloc_eedad3e078da48d32cde52574933c09c = private unnamed_addr constant <{ ptr, [16 x i8] }> <{ ptr @alloc_c0467cb26a6851be5c0f7c9585fd6770, [16 x i8] c"I\00\00\00\00\00\00\00Y\07\00\00$\00\00\00" }>, align 8

; <std::thread::builder::Builder>::spawn_unchecked::<thread::main::{closure#0}, ()>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvMNtNtCs7dz5ZklJ0d7_3std6thread7builderNtB3_7Builder15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEB1c_(ptr sret([24 x i8]) align 8 %_0, ptr align 8 %self, ptr %f) unnamed_addr #0 {
start:
  %v = alloca [24 x i8], align 8
  %val = alloca [24 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %_7 = alloca [24 x i8], align 8
  %_6 = alloca [24 x i8], align 8
  %name = alloca [24 x i8], align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %name, ptr align 8 %0, i64 24, i1 false)
  %stack_size.0 = load i64, ptr %self, align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 8
  %stack_size.1 = load i64, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %self, i64 40
  %3 = load i8, ptr %2, align 8
  %no_hooks = trunc nuw i8 %3 to i1
; call std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>
  call void @_RINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEB10_(ptr sret([24 x i8]) align 8 %self1, ptr align 8 %name, i64 %stack_size.0, i64 %stack_size.1, i1 zeroext %no_hooks, ptr null, ptr %f)
  %4 = load ptr, ptr %self1, align 8
  %5 = ptrtoint ptr %4 to i64
  %6 = icmp eq i64 %5, 0
  %_11 = select i1 %6, i64 1, i64 0
  %7 = trunc nuw i64 %_11 to i1
  br i1 %7, label %bb4, label %bb5

bb4:                                              ; preds = %start
  %8 = getelementptr inbounds i8, ptr %self1, i64 8
  %e = load ptr, ptr %8, align 8
  %9 = getelementptr inbounds i8, ptr %_7, i64 8
  store ptr %e, ptr %9, align 8
  store ptr null, ptr %_7, align 8
  %10 = getelementptr inbounds i8, ptr %_7, i64 8
  %residual = load ptr, ptr %10, align 8
  %11 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %residual, ptr %11, align 8
  store ptr null, ptr %_0, align 8
  br label %bb3

bb5:                                              ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %v, ptr align 8 %self1, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_7, ptr align 8 %v, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %val, ptr align 8 %_7, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_6, ptr align 8 %val, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_0, ptr align 8 %_6, i64 24, i1 false)
  br label %bb3

bb3:                                              ; preds = %bb4, %bb5
  ret void

bb2:                                              ; No predecessors!
  unreachable
}

; <core::fmt::rt::Argument>::new_debug::<&dyn core::fmt::Debug>
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RINvMNtNtCslH02haMvknO_4core3fmt2rtNtB3_8Argument9new_debugRDNtB5_5DebugEL_ECs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_0, ptr align 8 %x) unnamed_addr #1 {
start:
  %_2 = alloca [16 x i8], align 8
  store ptr %x, ptr %_2, align 8
  %0 = getelementptr inbounds i8, ptr %_2, i64 8
  store ptr @_RNvXs1g_NtCslH02haMvknO_4core3fmtRDNtB6_5DebugEL_Bx_3fmtCs1ZQ7WksYxcw_6thread, ptr %0, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_0, ptr align 8 %_2, i64 16, i1 false)
  ret void
}

; <core::fmt::Arguments>::new::<29, 1>
; Function Attrs: inlinehint nonlazybind uwtable
define internal { ptr, ptr } @_RINvMs2_NtCslH02haMvknO_4core3fmtNtB6_9Arguments3newKj1d_Kj1_ECs1ZQ7WksYxcw_6thread(ptr align 1 %template, ptr align 8 %args) unnamed_addr #1 {
start:
  %0 = insertvalue { ptr, ptr } poison, ptr %template, 0
  %1 = insertvalue { ptr, ptr } %0, ptr %args, 1
  ret { ptr, ptr } %1
}

; std::io::default_write_fmt::<std::sys::stdio::unix::Stderr>
; Function Attrs: nonlazybind uwtable
define internal ptr @_RINvNtCs7dz5ZklJ0d7_3std2io17default_write_fmtNtNtNtNtB4_3sys5stdio4unix6StderrECs1ZQ7WksYxcw_6thread(ptr align 1 %this, ptr %args.0, ptr %args.1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %output = alloca [16 x i8], align 8
  %_0 = alloca [8 x i8], align 8
  store ptr %this, ptr %output, align 8
  %1 = getelementptr inbounds i8, ptr %output, i64 8
  store ptr null, ptr %1, align 8
; invoke core::fmt::write
  %_4 = invoke zeroext i1 @_ZN4core3fmt5write17h83ebb4d32483be9eE(ptr align 1 %output, ptr align 8 @vtable.0, ptr %args.0, ptr %args.1)
          to label %bb1 unwind label %cleanup

bb7:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtBN_3sys5stdio4unix6StderrEECs1ZQ7WksYxcw_6thread(ptr align 8 %output) #22
          to label %bb8 unwind label %terminate

cleanup:                                          ; preds = %bb6, %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb7

bb1:                                              ; preds = %start
  %_7 = zext i1 %_4 to i64
  %6 = trunc nuw i64 %_7 to i1
  br i1 %6, label %bb3, label %bb4

bb3:                                              ; preds = %bb1
  %7 = getelementptr inbounds i8, ptr %output, i64 8
  %8 = load ptr, ptr %7, align 8
  %9 = ptrtoint ptr %8 to i64
  %10 = icmp eq i64 %9, 0
  %_13 = select i1 %10, i64 0, i64 1
  %_12 = icmp eq i64 %_13, 0
  %_8 = xor i1 %_12, true
  br i1 %_8, label %bb5, label %bb6

bb4:                                              ; preds = %bb1
  store ptr null, ptr %_0, align 8
  %11 = getelementptr inbounds i8, ptr %output, i64 8
; call core::ptr::drop_in_place::<core::result::Result<(), std::io::error::Error>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorEECs1ZQ7WksYxcw_6thread(ptr align 8 %11)
  br label %bb9

bb9:                                              ; preds = %bb5, %bb4
  %12 = load ptr, ptr %_0, align 8
  ret ptr %12

bb6:                                              ; preds = %bb3
; invoke core::panicking::panic_fmt
  invoke void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_a439077caaee6bab9af745f1531d72a4, ptr inttoptr (i64 173 to ptr), ptr align 8 @alloc_c82485b81b33571158e0007ce62b70cf) #23
          to label %unreachable unwind label %cleanup

bb5:                                              ; preds = %bb3
  %13 = getelementptr inbounds i8, ptr %output, i64 8
  %14 = load ptr, ptr %13, align 8
  store ptr %14, ptr %_0, align 8
  br label %bb9

unreachable:                                      ; preds = %bb6
  unreachable

bb2:                                              ; No predecessors!
  unreachable

terminate:                                        ; preds = %bb7
  %15 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb8:                                              ; preds = %bb7
  %16 = load ptr, ptr %0, align 8
  %17 = getelementptr inbounds i8, ptr %0, i64 8
  %18 = load i32, ptr %17, align 8
  %19 = insertvalue { ptr, i32 } poison, ptr %16, 0
  %20 = insertvalue { ptr, i32 } %19, i32 %18, 1
  resume { ptr, i32 } %20
}

; std::rt::lang_start::<()>
; Function Attrs: nonlazybind uwtable
define hidden i64 @_RINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuECs1ZQ7WksYxcw_6thread(ptr %main, i64 %argc, ptr %argv, i8 %sigpipe) unnamed_addr #0 {
start:
  %_7 = alloca [8 x i8], align 8
  store ptr %main, ptr %_7, align 8
; call std::rt::lang_start_internal
  %_0 = call i64 @_ZN3std2rt19lang_start_internal17h74b643a2cc7fe3b4E(ptr align 1 %_7, ptr align 8 @vtable.1, i64 %argc, ptr %argv, i8 %sigpipe)
  ret i64 %_0
}

; std::env::var_os::<&str>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCs7dz5ZklJ0d7_3std3env6var_osReECs1ZQ7WksYxcw_6thread(ptr sret([24 x i8]) align 8 %_0, ptr align 1 %0, i64 %1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %2 = alloca [16 x i8], align 8
  %key = alloca [16 x i8], align 8
  store ptr %0, ptr %key, align 8
  %3 = getelementptr inbounds i8, ptr %key, i64 8
  store i64 %1, ptr %3, align 8
; invoke <&str as core::convert::AsRef<std::ffi::os_str::OsStr>>::as_ref
  %4 = invoke { ptr, i64 } @_RNvXNtCslH02haMvknO_4core7convertReINtB2_5AsRefNtNtNtCs7dz5ZklJ0d7_3std3ffi6os_str5OsStrE6as_refCs1ZQ7WksYxcw_6thread(ptr align 8 %key)
          to label %bb1 unwind label %cleanup

bb4:                                              ; preds = %cleanup
  %5 = load ptr, ptr %2, align 8
  %6 = getelementptr inbounds i8, ptr %2, i64 8
  %7 = load i32, ptr %6, align 8
  %8 = insertvalue { ptr, i32 } poison, ptr %5, 0
  %9 = insertvalue { ptr, i32 } %8, i32 %7, 1
  resume { ptr, i32 } %9

cleanup:                                          ; preds = %bb1, %start
  %10 = landingpad { ptr, i32 }
          cleanup
  %11 = extractvalue { ptr, i32 } %10, 0
  %12 = extractvalue { ptr, i32 } %10, 1
  store ptr %11, ptr %2, align 8
  %13 = getelementptr inbounds i8, ptr %2, i64 8
  store i32 %12, ptr %13, align 8
  br label %bb4

bb1:                                              ; preds = %start
  %_2.0 = extractvalue { ptr, i64 } %4, 0
  %_2.1 = extractvalue { ptr, i64 } %4, 1
; invoke std::env::_var_os
  invoke void @_ZN3std3env7_var_os17hf92937d44c6b6240E(ptr sret([24 x i8]) align 8 %_0, ptr align 1 %_2.0, i64 %_2.1)
          to label %bb2 unwind label %cleanup

bb2:                                              ; preds = %bb1
  ret void
}

; core::intrinsics::is_val_statically_known::<bool>
; Function Attrs: nounwind nonlazybind uwtable
define internal zeroext i1 @_RINvNtCslH02haMvknO_4core10intrinsics23is_val_statically_knownbECs1ZQ7WksYxcw_6thread(i1 zeroext %_arg) unnamed_addr #2 {
start:
  ret i1 false
}

; core::ptr::drop_in_place::<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_ECs1ZQ7WksYxcw_6thread(ptr align 1 %_1.0, ptr align 8 %_1.1) unnamed_addr #0 {
start:
  %0 = getelementptr inbounds i8, ptr %_1.1, i64 0
  %1 = load ptr, ptr %0, align 8, !invariant.load !4
  %2 = icmp ne ptr %1, null
  br i1 %2, label %is_not_null, label %bb1

is_not_null:                                      ; preds = %start
  call void %1(ptr %_1.0) #25
  br label %bb1

bb1:                                              ; preds = %is_not_null, %start
  ret void
}

; core::ptr::drop_in_place::<dyn core::any::Any + core::marker::Send>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_ECs1ZQ7WksYxcw_6thread(ptr align 1 %_1.0, ptr align 8 %_1.1) unnamed_addr #0 {
start:
  %0 = getelementptr inbounds i8, ptr %_1.1, i64 0
  %1 = load ptr, ptr %0, align 8, !invariant.load !4
  %2 = icmp ne ptr %1, null
  br i1 %2, label %is_not_null, label %bb1

is_not_null:                                      ; preds = %start
  call void %1(ptr %_1.0) #25
  br label %bb1

bb1:                                              ; preds = %is_not_null, %start
  ret void
}

; core::ptr::drop_in_place::<dyn core::error::Error + core::marker::Send + core::marker::Sync>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeDNtNtB4_5error5ErrorNtNtB4_6marker4SendNtB12_4SyncEL_ECs1ZQ7WksYxcw_6thread(ptr align 1 %_1.0, ptr align 8 %_1.1) unnamed_addr #0 {
start:
  %0 = getelementptr inbounds i8, ptr %_1.1, i64 0
  %1 = load ptr, ptr %0, align 8, !invariant.load !4
  %2 = icmp ne ptr %1, null
  br i1 %2, label %is_not_null, label %bb1

is_not_null:                                      ; preds = %start
  call void %1(ptr %_1.0) #25
  br label %bb1

bb1:                                              ; preds = %is_not_null, %start
  ret void
}

; core::ptr::drop_in_place::<core::pin::Pin<alloc::sync::Arc<std::thread::thread::Inner, std::alloc::System>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_3pin3PinINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6thread5InnerNtNtB1A_5alloc6SystemEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::thread::Inner, std::alloc::System>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6thread5InnerNtNtB1k_5alloc6SystemEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<core::cell::UnsafeCell<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_4cell10UnsafeCellINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %_2 = load i64, ptr %_1, align 8
  %0 = icmp eq i64 %_2, 0
  br i1 %0, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
; call core::ptr::drop_in_place::<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %1)
  br label %bb1
}

; core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::scoped::ScopeData>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = ptrtoint ptr %0 to i64
  %2 = icmp eq i64 %1, 0
  %_2 = select i1 %2, i64 0, i64 1
  %3 = icmp eq i64 %_2, 0
  br i1 %3, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::scoped::ScopeData>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  br label %bb1
}

; core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::spawnhook::SpawnHook>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = ptrtoint ptr %0 to i64
  %2 = icmp eq i64 %1, 0
  %_2 = select i1 %2, i64 0, i64 1
  %3 = icmp eq i64 %_2, 0
  br i1 %3, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::spawnhook::SpawnHook>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  br label %bb1
}

; core::ptr::drop_in_place::<core::option::Option<alloc::string::String>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionNtNtCshQKOepsJxml_5alloc6string6StringEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load i64, ptr %_1, align 8
  %1 = icmp eq i64 %0, -9223372036854775808
  %_2 = select i1 %1, i64 0, i64 1
  %2 = icmp eq i64 %_2, 0
  br i1 %2, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::string::String>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtCshQKOepsJxml_5alloc6string6StringECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  br label %bb1
}

; core::ptr::drop_in_place::<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  %2 = load ptr, ptr %1, align 8
  %3 = ptrtoint ptr %0 to i64
  %4 = icmp eq i64 %3, 0
  %_2 = select i1 %4, i64 0, i64 1
  %5 = icmp eq i64 %_2, 0
  br i1 %5, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  br label %bb1
}

; core::ptr::drop_in_place::<core::result::Result<(), std::io::error::Error>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load ptr, ptr %_1, align 8
  %1 = ptrtoint ptr %0 to i64
  %2 = icmp eq i64 %1, 0
  %_2 = select i1 %2, i64 0, i64 1
  %3 = icmp eq i64 %_2, 0
  br i1 %3, label %bb1, label %bb2

bb1:                                              ; preds = %bb2, %start
  ret void

bb2:                                              ; preds = %start
; call core::ptr::drop_in_place::<std::io::error::Error>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  br label %bb1
}

; core::ptr::drop_in_place::<alloc::vec::Vec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc3vec3VecINtNtBL_5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
; invoke <alloc::vec::Vec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>> as core::ops::drop::Drop>::drop
  invoke void @_RNvXso_NtCshQKOepsJxml_5alloc3vecINtB5_3VecINtNtB7_5boxed3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtB15_6marker4SendEL_EENtNtB13_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb4 unwind label %cleanup

bb3:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<alloc::raw_vec::RawVec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc7raw_vec6RawVecINtNtBL_5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  br label %bb3

bb4:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::raw_vec::RawVec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc7raw_vec6RawVecINtNtBL_5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %6 = load ptr, ptr %0, align 8
  %7 = getelementptr inbounds i8, ptr %0, i64 8
  %8 = load i32, ptr %7, align 8
  %9 = insertvalue { ptr, i32 } poison, ptr %6, 0
  %10 = insertvalue { ptr, i32 } %9, i32 %8, 1
  resume { ptr, i32 } %10
}

; core::ptr::drop_in_place::<alloc::vec::Vec<u8>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc3vec3VechEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
; invoke <alloc::vec::Vec<T,A> as core::ops::drop::Drop>::drop
  invoke void @"_ZN70_$LT$alloc..vec..Vec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17haf58997aa264ba29E"(ptr align 8 %_1)
          to label %bb4 unwind label %cleanup

bb3:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<alloc::raw_vec::RawVec<u8>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc7raw_vec6RawVechEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  br label %bb3

bb4:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::raw_vec::RawVec<u8>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc7raw_vec6RawVechEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %6 = load ptr, ptr %0, align 8
  %7 = getelementptr inbounds i8, ptr %0, i64 8
  %8 = load i32, ptr %7, align 8
  %9 = insertvalue { ptr, i32 } poison, ptr %6, 0
  %10 = insertvalue { ptr, i32 } %9, i32 %8, 1
  resume { ptr, i32 } %10
}

; core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Arc<std::thread::lifecycle::Packet<()>> as core::ops::drop::Drop>::drop
  call void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::scoped::ScopeData>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Arc<std::thread::scoped::ScopeData> as core::ops::drop::Drop>::drop
  call void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::thread::Inner, std::alloc::System>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6thread5InnerNtNtB1k_5alloc6SystemEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Arc<std::thread::thread::Inner, std::alloc::System> as core::ops::drop::Drop>::drop
  call void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6thread5InnerNtNtBM_5alloc6SystemENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::spawnhook::SpawnHook>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Arc<std::thread::spawnhook::SpawnHook> as core::ops::drop::Drop>::drop
  call void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Arc<i32>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArclEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Arc<i32> as core::ops::drop::Drop>::drop
  call void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Weak<std::thread::lifecycle::Packet<()>, &alloc::alloc::Global>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeakINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuERNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Weak<std::thread::lifecycle::Packet<()>, &alloc::alloc::Global> as core::ops::drop::Drop>::drop
  call void @_RNvXsO_NtCshQKOepsJxml_5alloc4syncINtB5_4WeakINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuERNtNtB7_5alloc6GlobalENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Weak<std::thread::scoped::ScopeData, &alloc::alloc::Global>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeakNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataRNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Weak<std::thread::scoped::ScopeData, &alloc::alloc::Global> as core::ops::drop::Drop>::drop
  call void @_RNvXsO_NtCshQKOepsJxml_5alloc4syncINtB5_4WeakNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataRNtNtB7_5alloc6GlobalENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::Weak<i32, &alloc::alloc::Global>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeaklRNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::sync::Weak<i32, &alloc::alloc::Global> as core::ops::drop::Drop>::drop
  call void @_RNvXsO_NtCshQKOepsJxml_5alloc4syncINtB5_4WeaklRNtNtB7_5alloc6GlobalENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<alloc::sync::ArcInner<std::thread::lifecycle::Packet<()>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync8ArcInnerINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 16
; call core::ptr::drop_in_place::<std::thread::lifecycle::Packet<()>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEECs1ZQ7WksYxcw_6thread(ptr align 8 %0)
  ret void
}

; core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_6.0 = load ptr, ptr %_1, align 8
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  %_6.1 = load ptr, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %_6.1, i64 0
  %3 = load ptr, ptr %2, align 8, !invariant.load !4
  %4 = icmp ne ptr %3, null
  br i1 %4, label %is_not_null, label %bb3

is_not_null:                                      ; preds = %start
  invoke void %3(ptr %_6.0)
          to label %bb3 unwind label %cleanup

bb3:                                              ; preds = %is_not_null, %start
; call <alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send> as core::ops::drop::Drop>::drop
  call void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtBP_6marker4SendEL_ENtNtBN_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void

bb4:                                              ; preds = %cleanup
; invoke <alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send> as core::ops::drop::Drop>::drop
  invoke void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtBP_6marker4SendEL_ENtNtBN_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %is_not_null
  %5 = landingpad { ptr, i32 }
          cleanup
  %6 = extractvalue { ptr, i32 } %5, 0
  %7 = extractvalue { ptr, i32 } %5, 1
  store ptr %6, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %7, ptr %8, align 8
  br label %bb4

terminate:                                        ; preds = %bb4
  %9 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb4
  %10 = load ptr, ptr %0, align 8
  %11 = getelementptr inbounds i8, ptr %0, i64 8
  %12 = load i32, ptr %11, align 8
  %13 = insertvalue { ptr, i32 } poison, ptr %10, 0
  %14 = insertvalue { ptr, i32 } %13, i32 %12, 1
  resume { ptr, i32 } %14
}

; core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_6.0 = load ptr, ptr %_1, align 8
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  %_6.1 = load ptr, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %_6.1, i64 0
  %3 = load ptr, ptr %2, align 8, !invariant.load !4
  %4 = icmp ne ptr %3, null
  br i1 %4, label %is_not_null, label %bb3

is_not_null:                                      ; preds = %start
  invoke void %3(ptr %_6.0)
          to label %bb3 unwind label %cleanup

bb3:                                              ; preds = %is_not_null, %start
; call <alloc::boxed::Box<dyn core::any::Any + core::marker::Send> as core::ops::drop::Drop>::drop
  call void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core3any3AnyNtNtBM_6marker4SendEL_ENtNtNtBM_3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void

bb4:                                              ; preds = %cleanup
; invoke <alloc::boxed::Box<dyn core::any::Any + core::marker::Send> as core::ops::drop::Drop>::drop
  invoke void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core3any3AnyNtNtBM_6marker4SendEL_ENtNtNtBM_3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %is_not_null
  %5 = landingpad { ptr, i32 }
          cleanup
  %6 = extractvalue { ptr, i32 } %5, 0
  %7 = extractvalue { ptr, i32 } %5, 1
  store ptr %6, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %7, ptr %8, align 8
  br label %bb4

terminate:                                        ; preds = %bb4
  %9 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb4
  %10 = load ptr, ptr %0, align 8
  %11 = getelementptr inbounds i8, ptr %0, i64 8
  %12 = load i32, ptr %11, align 8
  %13 = insertvalue { ptr, i32 } poison, ptr %10, 0
  %14 = insertvalue { ptr, i32 } %13, i32 %12, 1
  resume { ptr, i32 } %14
}

; core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::error::Error + core::marker::Send + core::marker::Sync>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_5error5ErrorNtNtB4_6marker4SendNtB1B_4SyncEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_6.0 = load ptr, ptr %_1, align 8
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
  %_6.1 = load ptr, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %_6.1, i64 0
  %3 = load ptr, ptr %2, align 8, !invariant.load !4
  %4 = icmp ne ptr %3, null
  br i1 %4, label %is_not_null, label %bb3

is_not_null:                                      ; preds = %start
  invoke void %3(ptr %_6.0)
          to label %bb3 unwind label %cleanup

bb3:                                              ; preds = %is_not_null, %start
; call <alloc::boxed::Box<dyn core::error::Error + core::marker::Send + core::marker::Sync> as core::ops::drop::Drop>::drop
  call void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core5error5ErrorNtNtBM_6marker4SendNtB1j_4SyncEL_ENtNtNtBM_3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void

bb4:                                              ; preds = %cleanup
; invoke <alloc::boxed::Box<dyn core::error::Error + core::marker::Send + core::marker::Sync> as core::ops::drop::Drop>::drop
  invoke void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core5error5ErrorNtNtBM_6marker4SendNtB1j_4SyncEL_ENtNtNtBM_3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %is_not_null
  %5 = landingpad { ptr, i32 }
          cleanup
  %6 = extractvalue { ptr, i32 } %5, 0
  %7 = extractvalue { ptr, i32 } %5, 1
  store ptr %6, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %7, ptr %8, align 8
  br label %bb4

terminate:                                        ; preds = %bb4
  %9 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb4
  %10 = load ptr, ptr %0, align 8
  %11 = getelementptr inbounds i8, ptr %0, i64 8
  %12 = load i32, ptr %11, align 8
  %13 = insertvalue { ptr, i32 } poison, ptr %10, 0
  %14 = insertvalue { ptr, i32 } %13, i32 %12, 1
  resume { ptr, i32 } %14
}

; core::ptr::drop_in_place::<alloc::boxed::Box<std::io::error::Custom>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_6 = load ptr, ptr %_1, align 8
; invoke core::ptr::drop_in_place::<std::io::error::Custom>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomECs1ZQ7WksYxcw_6thread(ptr align 8 %_6)
          to label %bb3 unwind label %cleanup

bb4:                                              ; preds = %cleanup
; invoke <alloc::boxed::Box<std::io::error::Custom> as core::ops::drop::Drop>::drop
  invoke void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  br label %bb4

bb3:                                              ; preds = %start
; call <alloc::boxed::Box<std::io::error::Custom> as core::ops::drop::Drop>::drop
  call void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void

terminate:                                        ; preds = %bb4
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb4
  %6 = load ptr, ptr %0, align 8
  %7 = getelementptr inbounds i8, ptr %0, i64 8
  %8 = load i32, ptr %7, align 8
  %9 = insertvalue { ptr, i32 } poison, ptr %6, 0
  %10 = insertvalue { ptr, i32 } %9, i32 %8, 1
  resume { ptr, i32 } %10
}

; core::ptr::drop_in_place::<alloc::raw_vec::RawVec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc7raw_vec6RawVecINtNtBL_5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::raw_vec::RawVec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>> as core::ops::drop::Drop>::drop
  call void @_RNvXs1_NtCshQKOepsJxml_5alloc7raw_vecINtB5_6RawVecINtNtB7_5boxed3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtB1c_6marker4SendEL_EENtNtB1a_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<alloc::raw_vec::RawVec<u8>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc7raw_vec6RawVechEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <alloc::raw_vec::RawVec<T,A> as core::ops::drop::Drop>::drop
  call void @"_ZN77_$LT$alloc..raw_vec..RawVec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hddb8cc8b3e3adb1fE"(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::io::error::ErrorData<alloc::boxed::Box<std::io::error::Custom>>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtNtCs7dz5ZklJ0d7_3std2io5error9ErrorDataINtNtCshQKOepsJxml_5alloc5boxed3BoxNtBJ_6CustomEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = load i8, ptr %_1, align 8
  %_2 = zext i8 %0 to i64
  switch i64 %_2, label %bb2 [
    i64 0, label %bb1
    i64 1, label %bb1
    i64 2, label %bb1
  ]

bb2:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
; call core::ptr::drop_in_place::<alloc::boxed::Box<std::io::error::Custom>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomEECs1ZQ7WksYxcw_6thread(ptr align 8 %1)
  br label %bb1

bb1:                                              ; preds = %bb2, %start, %start, %start
  ret void
}

; core::ptr::drop_in_place::<std::thread::lifecycle::Packet<()>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
; invoke <std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop
  invoke void @_RNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB5_6PacketuENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb6 unwind label %cleanup

bb4:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::scoped::ScopeData>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb3 unwind label %terminate

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  br label %bb4

bb6:                                              ; preds = %start
; invoke core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::scoped::ScopeData>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb5 unwind label %cleanup1

bb3:                                              ; preds = %bb4, %cleanup1
  %5 = getelementptr inbounds i8, ptr %_1, i64 8
; invoke core::ptr::drop_in_place::<core::cell::UnsafeCell<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_4cell10UnsafeCellINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEEECs1ZQ7WksYxcw_6thread(ptr align 8 %5) #22
          to label %bb1 unwind label %terminate

cleanup1:                                         ; preds = %bb6
  %6 = landingpad { ptr, i32 }
          cleanup
  %7 = extractvalue { ptr, i32 } %6, 0
  %8 = extractvalue { ptr, i32 } %6, 1
  store ptr %7, ptr %0, align 8
  %9 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %8, ptr %9, align 8
  br label %bb3

bb5:                                              ; preds = %bb6
  %10 = getelementptr inbounds i8, ptr %_1, i64 8
; call core::ptr::drop_in_place::<core::cell::UnsafeCell<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_4cell10UnsafeCellINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEEECs1ZQ7WksYxcw_6thread(ptr align 8 %10)
  ret void

terminate:                                        ; preds = %bb3, %bb4
  %11 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %12 = load ptr, ptr %0, align 8
  %13 = getelementptr inbounds i8, ptr %0, i64 8
  %14 = load i32, ptr %13, align 8
  %15 = insertvalue { ptr, i32 } poison, ptr %12, 0
  %16 = insertvalue { ptr, i32 } %15, i32 %14, 1
  resume { ptr, i32 } %16
}

; core::ptr::drop_in_place::<std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtBN_3sys5stdio4unix6StderrEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
  %0 = getelementptr inbounds i8, ptr %_1, i64 8
; call core::ptr::drop_in_place::<core::result::Result<(), std::io::error::Error>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorEECs1ZQ7WksYxcw_6thread(ptr align 8 %0)
  ret void
}

; core::ptr::drop_in_place::<std::thread::lifecycle::spawn_unchecked::MaybeDangling<thread::main::{closure#0}>>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_unchecked13MaybeDanglingNCNvCs1ZQ7WksYxcw_6thread4main0EEB1Y_(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <std::thread::lifecycle::spawn_unchecked::MaybeDangling<thread::main::{closure#0}> as core::ops::drop::Drop>::drop
  call void @_RNvXs_NvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedINtB4_13MaybeDanglingNCNvCs1ZQ7WksYxcw_6thread4main0ENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropB1p_(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0EB1J_(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %1 = getelementptr inbounds i8, ptr %_1, i64 40
; invoke core::ptr::drop_in_place::<std::thread::lifecycle::spawn_unchecked::MaybeDangling<thread::main::{closure#0}>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_unchecked13MaybeDanglingNCNvCs1ZQ7WksYxcw_6thread4main0EEB1Y_(ptr align 8 %1)
          to label %bb6 unwind label %cleanup

bb4:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<std::thread::spawnhook::ChildSpawnHooks>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook15ChildSpawnHooksECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb3 unwind label %terminate

cleanup:                                          ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb4

bb6:                                              ; preds = %start
; invoke core::ptr::drop_in_place::<std::thread::spawnhook::ChildSpawnHooks>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook15ChildSpawnHooksECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb5 unwind label %cleanup1

bb3:                                              ; preds = %bb4, %cleanup1
  %6 = getelementptr inbounds i8, ptr %_1, i64 32
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %6) #22
          to label %bb1 unwind label %terminate

cleanup1:                                         ; preds = %bb6
  %7 = landingpad { ptr, i32 }
          cleanup
  %8 = extractvalue { ptr, i32 } %7, 0
  %9 = extractvalue { ptr, i32 } %7, 1
  store ptr %8, ptr %0, align 8
  %10 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %9, ptr %10, align 8
  br label %bb3

bb5:                                              ; preds = %bb6
  %11 = getelementptr inbounds i8, ptr %_1, i64 32
; call core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %11)
  ret void

terminate:                                        ; preds = %bb3, %bb4
  %12 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %13 = load ptr, ptr %0, align 8
  %14 = getelementptr inbounds i8, ptr %0, i64 8
  %15 = load i32, ptr %14, align 8
  %16 = insertvalue { ptr, i32 } poison, ptr %13, 0
  %17 = insertvalue { ptr, i32 } %16, i32 %15, 1
  resume { ptr, i32 } %17
}

; core::ptr::drop_in_place::<thread::main::{closure#0}>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCNvCs1ZQ7WksYxcw_6thread4main0EBK_(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<alloc::sync::Arc<i32>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArclEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<alloc::string::String>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtCshQKOepsJxml_5alloc6string6StringECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<alloc::vec::Vec<u8>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc3vec3VechEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::io::error::Error>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<std::io::error::repr_bitpacked::Repr>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked4ReprECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::io::error::Custom>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::error::Error + core::marker::Send + core::marker::Sync>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_5error5ErrorNtNtB4_6marker4SendNtB1B_4SyncEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::ffi::os_str::OsString>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std3ffi6os_str8OsStringECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<std::sys::os_str::bytes::Buf>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtNtCs7dz5ZklJ0d7_3std3sys6os_str5bytes3BufECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::thread::scoped::ScopeData>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<std::thread::thread::Thread>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::thread::thread::Thread>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<core::pin::Pin<alloc::sync::Arc<std::thread::thread::Inner, std::alloc::System>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_3pin3PinINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6thread5InnerNtNtB1A_5alloc6SystemEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<std::thread::lifecycle::ThreadInit>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle10ThreadInitECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
; invoke core::ptr::drop_in_place::<std::thread::thread::Thread>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb4 unwind label %cleanup

bb3:                                              ; preds = %cleanup
  %1 = getelementptr inbounds i8, ptr %_1, i64 8
; invoke core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb3

bb4:                                              ; preds = %start
  %6 = getelementptr inbounds i8, ptr %_1, i64 8
; call core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %6)
  ret void

terminate:                                        ; preds = %bb3
  %7 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %8 = load ptr, ptr %0, align 8
  %9 = getelementptr inbounds i8, ptr %0, i64 8
  %10 = load i32, ptr %9, align 8
  %11 = insertvalue { ptr, i32 } poison, ptr %8, 0
  %12 = insertvalue { ptr, i32 } %11, i32 %10, 1
  resume { ptr, i32 } %12
}

; core::ptr::drop_in_place::<std::thread::spawnhook::SpawnHooks>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook10SpawnHooksECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
; invoke <std::thread::spawnhook::SpawnHooks as core::ops::drop::Drop>::drop
  invoke void @"_ZN76_$LT$std..thread..spawnhook..SpawnHooks$u20$as$u20$core..ops..drop..Drop$GT$4drop17h74e13c3635814221E"(ptr align 8 %_1)
          to label %bb4 unwind label %cleanup

bb3:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::spawnhook::SpawnHook>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %start
  %1 = landingpad { ptr, i32 }
          cleanup
  %2 = extractvalue { ptr, i32 } %1, 0
  %3 = extractvalue { ptr, i32 } %1, 1
  store ptr %2, ptr %0, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %3, ptr %4, align 8
  br label %bb3

bb4:                                              ; preds = %start
; call core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::spawnhook::SpawnHook>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %5 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %6 = load ptr, ptr %0, align 8
  %7 = getelementptr inbounds i8, ptr %0, i64 8
  %8 = load i32, ptr %7, align 8
  %9 = insertvalue { ptr, i32 } poison, ptr %6, 0
  %10 = insertvalue { ptr, i32 } %9, i32 %8, 1
  resume { ptr, i32 } %10
}

; core::ptr::drop_in_place::<std::thread::spawnhook::ChildSpawnHooks>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook15ChildSpawnHooksECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %1 = getelementptr inbounds i8, ptr %_1, i64 24
; invoke core::ptr::drop_in_place::<std::thread::spawnhook::SpawnHooks>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook10SpawnHooksECs1ZQ7WksYxcw_6thread(ptr align 8 %1)
          to label %bb4 unwind label %cleanup

bb3:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<alloc::vec::Vec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc3vec3VecINtNtBL_5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #22
          to label %bb1 unwind label %terminate

cleanup:                                          ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb3

bb4:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::vec::Vec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc3vec3VecINtNtBL_5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void

terminate:                                        ; preds = %bb3
  %6 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb1:                                              ; preds = %bb3
  %7 = load ptr, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  %9 = load i32, ptr %8, align 8
  %10 = insertvalue { ptr, i32 } poison, ptr %7, 0
  %11 = insertvalue { ptr, i32 } %10, i32 %9, 1
  resume { ptr, i32 } %11
}

; core::ptr::drop_in_place::<std::io::error::repr_bitpacked::Repr>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked4ReprECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call <std::io::error::repr_bitpacked::Repr as core::ops::drop::Drop>::drop
  call void @_RNvXs1_NtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpackedNtB5_4ReprNtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %_1) #25
  ret void
}

; core::ptr::drop_in_place::<std::sys::os_str::bytes::Buf>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtNtCs7dz5ZklJ0d7_3std3sys6os_str5bytes3BufECs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<alloc::vec::Vec<u8>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc3vec3VechEECs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
  ret void
}

; core::ptr::drop_in_place::<[alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>]>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeSINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_1.0, i64 %_1.1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_3 = alloca [8 x i8], align 8
  store i64 0, ptr %_3, align 8
  br label %bb6

bb6:                                              ; preds = %bb5, %start
  %1 = load i64, ptr %_3, align 8
  %_7 = icmp eq i64 %1, %_1.1
  br i1 %_7, label %bb1, label %bb5

bb5:                                              ; preds = %bb6
  %2 = load i64, ptr %_3, align 8
  %_6 = getelementptr inbounds nuw %"alloc::boxed::Box<dyn core::ops::function::FnOnce() + core::marker::Send>", ptr %_1.0, i64 %2
  %3 = load i64, ptr %_3, align 8
  %4 = add i64 %3, 1
  store i64 %4, ptr %_3, align 8
; invoke core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_6)
          to label %bb6 unwind label %cleanup

bb1:                                              ; preds = %bb6
  ret void

bb4:                                              ; preds = %bb3, %cleanup
  %5 = load i64, ptr %_3, align 8
  %_5 = icmp eq i64 %5, %_1.1
  br i1 %_5, label %bb2, label %bb3

cleanup:                                          ; preds = %bb5
  %6 = landingpad { ptr, i32 }
          cleanup
  %7 = extractvalue { ptr, i32 } %6, 0
  %8 = extractvalue { ptr, i32 } %6, 1
  store ptr %7, ptr %0, align 8
  %9 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %8, ptr %9, align 8
  br label %bb4

bb3:                                              ; preds = %bb4
  %10 = load i64, ptr %_3, align 8
  %_4 = getelementptr inbounds nuw %"alloc::boxed::Box<dyn core::ops::function::FnOnce() + core::marker::Send>", ptr %_1.0, i64 %10
  %11 = load i64, ptr %_3, align 8
  %12 = add i64 %11, 1
  store i64 %12, ptr %_3, align 8
; invoke core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_4) #22
          to label %bb4 unwind label %terminate

bb2:                                              ; preds = %bb4
  %13 = load ptr, ptr %0, align 8
  %14 = getelementptr inbounds i8, ptr %0, i64 8
  %15 = load i32, ptr %14, align 8
  %16 = insertvalue { ptr, i32 } poison, ptr %13, 0
  %17 = insertvalue { ptr, i32 } %16, i32 %15, 1
  resume { ptr, i32 } %17

terminate:                                        ; preds = %bb3
  %18 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable
}

; std::sys::backtrace::__rust_begin_short_backtrace::<fn(), ()>
; Function Attrs: noinline nonlazybind uwtable
define internal void @_RINvNtNtCs7dz5ZklJ0d7_3std3sys9backtrace28___rust_begin_short_backtraceFEuuECs1ZQ7WksYxcw_6thread(ptr %f) unnamed_addr #3 {
start:
; call <fn() as core::ops::function::FnOnce<()>>::call_once
  call void @_RNvYFEuINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr %f) #25
  call void asm sideeffect "", "~{memory}"(), !srcloc !5
  ret void
}

; std::sys::backtrace::__rust_begin_short_backtrace::<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}::{closure#0}, ()>
; Function Attrs: noinline nonlazybind uwtable
define internal void @_RINvNtNtCs7dz5ZklJ0d7_3std3sys9backtrace28___rust_begin_short_backtraceNCNCNCINvNtNtB6_6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_000uEB1Z_(ptr align 8 %f) unnamed_addr #3 {
start:
; call std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}::{closure#0}
  call void @_RNCNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_000B16_(ptr align 8 %f) #25
  call void asm sideeffect "", "~{memory}"(), !srcloc !5
  ret void
}

; std::sys::backtrace::__rust_begin_short_backtrace::<thread::main::{closure#0}, ()>
; Function Attrs: noinline nonlazybind uwtable
define internal void @_RINvNtNtCs7dz5ZklJ0d7_3std3sys9backtrace28___rust_begin_short_backtraceNCNvCs1ZQ7WksYxcw_6thread4main0uEB1b_(ptr %f) unnamed_addr #3 {
start:
; call thread::main::{closure#0}
  call void @_RNCNvCs1ZQ7WksYxcw_6thread4main0B3_(ptr %f) #25
  call void asm sideeffect "", "~{memory}"(), !srcloc !5
  ret void
}

; std::thread::functions::spawn::<thread::main::{closure#0}, ()>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtNtCs7dz5ZklJ0d7_3std6thread9functions5spawnNCNvCs1ZQ7WksYxcw_6thread4main0uEBP_(ptr sret([24 x i8]) align 8 %_0, ptr %f) unnamed_addr #0 {
start:
  %_4 = alloca [24 x i8], align 8
  %self = alloca [48 x i8], align 8
  %_2 = alloca [24 x i8], align 8
  store i64 -9223372036854775808, ptr %_4, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %0, ptr align 8 %_4, i64 24, i1 false)
  %1 = load i64, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %2 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store i64 %1, ptr %self, align 8
  %3 = getelementptr inbounds i8, ptr %self, i64 8
  store i64 %2, ptr %3, align 8
  %4 = getelementptr inbounds i8, ptr %self, i64 40
  store i8 0, ptr %4, align 8
; call <std::thread::builder::Builder>::spawn_unchecked::<thread::main::{closure#0}, ()>
  call void @_RINvMNtNtCs7dz5ZklJ0d7_3std6thread7builderNtB3_7Builder15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEB1c_(ptr sret([24 x i8]) align 8 %_2, ptr align 8 %self, ptr %f)
; call <core::result::Result<std::thread::join_handle::JoinHandle<()>, std::io::error::Error>>::expect
  call void @_RNvMNtCslH02haMvknO_4core6resultINtB2_6ResultINtNtNtCs7dz5ZklJ0d7_3std6thread11join_handle10JoinHandleuENtNtNtBO_2io5error5ErrorE6expectCs1ZQ7WksYxcw_6thread(ptr sret([24 x i8]) align 8 %_0, ptr align 8 %_2, ptr align 1 @alloc_e3605bf48dd8479a638909176cc37fce, i64 22, ptr align 8 @alloc_c5a85b368b01ca69818e4327bdc9b4aa) #25
  ret void
}

; std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>
; Function Attrs: nonlazybind uwtable
define internal void @_RINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEB10_(ptr sret([24 x i8]) align 8 %_0, ptr align 8 %name, i64 %0, i64 %1, i1 zeroext %no_hooks, ptr %2, ptr %3) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %4 = alloca [16 x i8], align 8
  %5 = alloca [16 x i8], align 8
  %6 = alloca [16 x i8], align 8
  %7 = alloca [8 x i8], align 8
  %8 = alloca [8 x i8], align 8
  %9 = alloca [16 x i8], align 8
  %_52 = alloca [8 x i8], align 8
  %_51 = alloca [48 x i8], align 8
  %_49 = alloca [24 x i8], align 8
  %_47 = alloca [1 x i8], align 1
  %_46 = alloca [1 x i8], align 1
  %_45 = alloca [1 x i8], align 1
  %_44 = alloca [1 x i8], align 1
  %_43 = alloca [1 x i8], align 1
  %self = alloca [16 x i8], align 8
  %_37 = alloca [16 x i8], align 8
  %_36 = alloca [24 x i8], align 8
  %_33 = alloca [24 x i8], align 8
  %_31 = alloca [48 x i8], align 8
  %rust_start = alloca [48 x i8], align 8
  %value = alloca [24 x i8], align 8
  %_15 = alloca [24 x i8], align 8
  %data = alloca [32 x i8], align 8
  %my_packet = alloca [8 x i8], align 8
  %hooks = alloca [32 x i8], align 8
  %_9 = alloca [24 x i8], align 8
  %thread = alloca [8 x i8], align 8
  %stack_size1 = alloca [8 x i8], align 8
  %f = alloca [8 x i8], align 8
  %scope_data = alloca [8 x i8], align 8
  %stack_size = alloca [16 x i8], align 8
  store i64 %0, ptr %stack_size, align 8
  %10 = getelementptr inbounds i8, ptr %stack_size, i64 8
  store i64 %1, ptr %10, align 8
  store ptr %2, ptr %scope_data, align 8
  store ptr %3, ptr %f, align 8
  store i8 1, ptr %_47, align 1
  store i8 1, ptr %_46, align 1
  store i8 1, ptr %_45, align 1
  %_48 = load i64, ptr %stack_size, align 8
  %11 = getelementptr inbounds i8, ptr %stack_size, i64 8
  %12 = load i64, ptr %11, align 8
  %13 = trunc nuw i64 %_48 to i1
  br i1 %13, label %bb31, label %bb30

bb31:                                             ; preds = %start
  %14 = getelementptr inbounds i8, ptr %stack_size, i64 8
  %15 = load i64, ptr %14, align 8
  store i64 %15, ptr %stack_size1, align 8
  br label %bb29

bb30:                                             ; preds = %start
; invoke std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#0}
  %16 = invoke i64 @_RNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uE0B12_()
          to label %bb45 unwind label %cleanup

bb26:                                             ; preds = %bb17, %cleanup
  %17 = load i8, ptr %_45, align 1
  %18 = trunc nuw i8 %17 to i1
  br i1 %18, label %bb25, label %bb18

cleanup:                                          ; preds = %bb13, %bb1, %bb29, %bb30
  %19 = landingpad { ptr, i32 }
          cleanup
  %20 = extractvalue { ptr, i32 } %19, 0
  %21 = extractvalue { ptr, i32 } %19, 1
  store ptr %20, ptr %9, align 8
  %22 = getelementptr inbounds i8, ptr %9, i64 8
  store i32 %21, ptr %22, align 8
  br label %bb26

bb45:                                             ; preds = %bb30
  store i64 %16, ptr %stack_size1, align 8
  br label %bb29

bb29:                                             ; preds = %bb31, %bb45
; invoke std::thread::id::ThreadId::new
  %id = invoke i64 @_ZN3std6thread2id8ThreadId3new17h9634a079542904faE()
          to label %bb1 unwind label %cleanup

bb1:                                              ; preds = %bb29
  store i8 0, ptr %_47, align 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_9, ptr align 8 %name, i64 24, i1 false)
; invoke std::thread::thread::Thread::new
  %23 = invoke ptr @_ZN3std6thread6thread6Thread3new17h41a8f2b84f36f158E(i64 %id, ptr align 8 %_9)
          to label %bb2 unwind label %cleanup

bb2:                                              ; preds = %bb1
  store ptr %23, ptr %thread, align 8
  br i1 %no_hooks, label %bb32, label %bb3

bb3:                                              ; preds = %bb2
; invoke std::thread::spawnhook::run_spawn_hooks
  invoke void @_ZN3std6thread9spawnhook15run_spawn_hooks17h2fd4e9ea418bb515E(ptr sret([32 x i8]) align 8 %hooks, ptr align 8 %thread)
          to label %bb4 unwind label %cleanup2

bb32:                                             ; preds = %bb2
  store i64 0, ptr %_49, align 8
  %24 = getelementptr inbounds i8, ptr %_49, i64 8
  store ptr inttoptr (i64 8 to ptr), ptr %24, align 8
  %25 = getelementptr inbounds i8, ptr %_49, i64 16
  store i64 0, ptr %25, align 8
  %26 = getelementptr inbounds i8, ptr %hooks, i64 24
  store ptr null, ptr %26, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %hooks, ptr align 8 %_49, i64 24, i1 false)
  store i8 1, ptr %_44, align 1
  br label %bb5

bb17:                                             ; preds = %bb23, %bb24, %cleanup2
; invoke core::ptr::drop_in_place::<std::thread::thread::Thread>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %thread) #22
          to label %bb26 unwind label %terminate

cleanup2:                                         ; preds = %bb3
  %27 = landingpad { ptr, i32 }
          cleanup
  %28 = extractvalue { ptr, i32 } %27, 0
  %29 = extractvalue { ptr, i32 } %27, 1
  store ptr %28, ptr %9, align 8
  %30 = getelementptr inbounds i8, ptr %9, i64 8
  store i32 %29, ptr %30, align 8
  br label %bb17

bb4:                                              ; preds = %bb3
  store i8 1, ptr %_44, align 1
  br label %bb5

bb5:                                              ; preds = %bb32, %bb4
  store i8 0, ptr %_46, align 1
  %_14 = load ptr, ptr %scope_data, align 8
  store i64 0, ptr %value, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_15, ptr align 8 %value, i64 24, i1 false)
  store ptr %_14, ptr %data, align 8
  %31 = getelementptr inbounds i8, ptr %data, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %31, ptr align 8 %_15, i64 24, i1 false)
  store i64 1, ptr %_52, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_51, ptr align 8 %_52, i64 8, i1 false)
  %32 = getelementptr inbounds i8, ptr %_51, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %32, ptr align 8 %_52, i64 8, i1 false)
  %33 = getelementptr inbounds i8, ptr %_51, i64 16
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %33, ptr align 8 %data, i64 32, i1 false)
; invoke alloc::alloc::exchange_malloc
  %_2.i = invoke ptr @_RNvNtCshQKOepsJxml_5alloc5alloc15exchange_mallocCs1ZQ7WksYxcw_6thread(i64 48, i64 8)
          to label %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxINtNtB4_4sync8ArcInnerINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEE3newCs1ZQ7WksYxcw_6thread.exit unwind label %cleanup.i

cleanup.i:                                        ; preds = %bb5
  %34 = landingpad { ptr, i32 }
          cleanup
  %35 = extractvalue { ptr, i32 } %34, 0
  %36 = extractvalue { ptr, i32 } %34, 1
  store ptr %35, ptr %6, align 8
  %37 = getelementptr inbounds i8, ptr %6, i64 8
  store i32 %36, ptr %37, align 8
; invoke core::ptr::drop_in_place::<alloc::sync::ArcInner<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync8ArcInnerINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_51) #22
          to label %bb3.i unwind label %terminate.i

terminate.i:                                      ; preds = %cleanup.i
  %38 = landingpad { ptr, i32 }
          cleanup
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb3.i:                                            ; preds = %cleanup.i
  %39 = load ptr, ptr %6, align 8
  %40 = getelementptr inbounds i8, ptr %6, i64 8
  %41 = load i32, ptr %40, align 8
  %42 = insertvalue { ptr, i32 } poison, ptr %39, 0
  %43 = insertvalue { ptr, i32 } %42, i32 %41, 1
  br label %cleanup3.body

_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxINtNtB4_4sync8ArcInnerINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEE3newCs1ZQ7WksYxcw_6thread.exit: ; preds = %bb5
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2.i, ptr align 8 %_51, i64 48, i1 false)
  br label %bb33

bb24:                                             ; preds = %bb16, %cleanup3.body
  %44 = load i8, ptr %_44, align 1
  %45 = trunc nuw i8 %44 to i1
  br i1 %45, label %bb23, label %bb17

cleanup3:                                         ; preds = %bb43
  %46 = landingpad { ptr, i32 }
          cleanup
  br label %cleanup3.body

cleanup3.body:                                    ; preds = %bb3.i, %cleanup3
  %eh.lpad-body = phi { ptr, i32 } [ %46, %cleanup3 ], [ %43, %bb3.i ]
  %47 = extractvalue { ptr, i32 } %eh.lpad-body, 0
  %48 = extractvalue { ptr, i32 } %eh.lpad-body, 1
  store ptr %47, ptr %9, align 8
  %49 = getelementptr inbounds i8, ptr %9, i64 8
  store i32 %48, ptr %49, align 8
  br label %bb24

bb33:                                             ; preds = %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxINtNtB4_4sync8ArcInnerINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEE3newCs1ZQ7WksYxcw_6thread.exit
  store ptr %_2.i, ptr %my_packet, align 8
  %_65 = load ptr, ptr %my_packet, align 8
  %50 = atomicrmw add ptr %_65, i64 1 monotonic, align 8
  store i64 %50, ptr %8, align 8
  %old_size = load i64, ptr %8, align 8
  %_60 = icmp ugt i64 %old_size, 9223372036854775807
  br i1 %_60, label %bb34, label %bb35

bb35:                                             ; preds = %bb33
  %ptr = load ptr, ptr %my_packet, align 8
  store i8 0, ptr %_45, align 1
  %x4 = load ptr, ptr %f, align 8
  store i8 0, ptr %_44, align 1
  store i8 1, ptr %_43, align 1
  %51 = getelementptr inbounds i8, ptr %rust_start, i64 40
  store ptr %x4, ptr %51, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %rust_start, ptr align 8 %hooks, i64 32, i1 false)
  %52 = getelementptr inbounds i8, ptr %rust_start, i64 32
  store ptr %ptr, ptr %52, align 8
  %_72 = load ptr, ptr %my_packet, align 8
  %53 = getelementptr inbounds i8, ptr %_72, i64 16
  %54 = load ptr, ptr %53, align 8
  %55 = ptrtoint ptr %54 to i64
  %56 = icmp eq i64 %55, 0
  %_23 = select i1 %56, i64 0, i64 1
  %57 = trunc nuw i64 %_23 to i1
  br i1 %57, label %bb6, label %bb8

bb34:                                             ; preds = %bb33
  call void @llvm.trap()
  unreachable

bb6:                                              ; preds = %bb35
  %58 = getelementptr inbounds i8, ptr %_72, i64 16
  %_74 = load ptr, ptr %58, align 8
  %_26 = getelementptr inbounds i8, ptr %_74, i64 16
; invoke std::thread::scoped::ScopeData::increment_num_running_threads
  invoke void @_ZN3std6thread6scoped9ScopeData29increment_num_running_threads17hb57741cf3b964554E(ptr align 8 %_26)
          to label %bb7 unwind label %cleanup5

bb8:                                              ; preds = %bb7, %bb35
  store i8 0, ptr %_43, align 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_31, ptr align 8 %rust_start, i64 48, i1 false)
; invoke alloc::alloc::exchange_malloc
  %_2.i8 = invoke ptr @_RNvNtCshQKOepsJxml_5alloc5alloc15exchange_mallocCs1ZQ7WksYxcw_6thread(i64 48, i64 8)
          to label %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0E3newB1H_.exit unwind label %cleanup.i9

cleanup.i9:                                       ; preds = %bb8
  %59 = landingpad { ptr, i32 }
          cleanup
  %60 = extractvalue { ptr, i32 } %59, 0
  %61 = extractvalue { ptr, i32 } %59, 1
  store ptr %60, ptr %5, align 8
  %62 = getelementptr inbounds i8, ptr %5, i64 8
  store i32 %61, ptr %62, align 8
; invoke core::ptr::drop_in_place::<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0EB1J_(ptr align 8 %_31) #22
          to label %bb3.i11 unwind label %terminate.i10

terminate.i10:                                    ; preds = %cleanup.i9
  %63 = landingpad { ptr, i32 }
          cleanup
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb3.i11:                                          ; preds = %cleanup.i9
  %64 = load ptr, ptr %5, align 8
  %65 = getelementptr inbounds i8, ptr %5, i64 8
  %66 = load i32, ptr %65, align 8
  %67 = insertvalue { ptr, i32 } poison, ptr %64, 0
  %68 = insertvalue { ptr, i32 } %67, i32 %66, 1
  br label %cleanup5.body

_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0E3newB1H_.exit: ; preds = %bb8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2.i8, ptr align 8 %_31, i64 48, i1 false)
  br label %bb9

bb22:                                             ; preds = %cleanup5.body
  %69 = load i8, ptr %_43, align 1
  %70 = trunc nuw i8 %69 to i1
  br i1 %70, label %bb21, label %bb16

cleanup5:                                         ; preds = %bb10, %bb6
  %71 = landingpad { ptr, i32 }
          cleanup
  br label %cleanup5.body17

cleanup5.body17:                                  ; preds = %bb3.i16, %cleanup5
  %eh.lpad-body18 = phi { ptr, i32 } [ %71, %cleanup5 ], [ %87, %bb3.i16 ]
  br label %cleanup5.body

cleanup5.body:                                    ; preds = %bb3.i11, %cleanup5.body17
  %eh.lpad-body12 = phi { ptr, i32 } [ %eh.lpad-body18, %cleanup5.body17 ], [ %68, %bb3.i11 ]
  %72 = extractvalue { ptr, i32 } %eh.lpad-body12, 0
  %73 = extractvalue { ptr, i32 } %eh.lpad-body12, 1
  store ptr %72, ptr %9, align 8
  %74 = getelementptr inbounds i8, ptr %9, i64 8
  store i32 %73, ptr %74, align 8
  br label %bb22

bb7:                                              ; preds = %bb6
  br label %bb8

bb9:                                              ; preds = %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0E3newB1H_.exit
  br label %bb37

bb37:                                             ; preds = %bb9
; call <core::ptr::non_null::NonNull<_>>::new_unchecked::precondition_check
  call void @_RNvNvMs1_NtNtCslH02haMvknO_4core3ptr8non_nullINtB7_7NonNullpE13new_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %_2.i8, ptr align 8 @alloc_f3e0677e290b352e2bbf29c71c865d8b) #26
  br label %bb39

bb39:                                             ; preds = %bb37
  %_94 = load ptr, ptr %thread, align 8
  %75 = atomicrmw add ptr %_94, i64 1 monotonic, align 8
  store i64 %75, ptr %7, align 8
  %old_size6 = load i64, ptr %7, align 8
  %_89 = icmp ugt i64 %old_size6, 9223372036854775807
  br i1 %_89, label %bb40, label %bb41

bb41:                                             ; preds = %bb39
  %ptr7 = load ptr, ptr %thread, align 8
  store ptr %ptr7, ptr %_33, align 8
  %76 = getelementptr inbounds i8, ptr %_33, i64 8
  store ptr %_2.i8, ptr %76, align 8
  %77 = getelementptr inbounds i8, ptr %76, i64 8
  store ptr @vtable.2, ptr %77, align 8
; invoke alloc::alloc::exchange_malloc
  %_2.i13 = invoke ptr @_RNvNtCshQKOepsJxml_5alloc5alloc15exchange_mallocCs1ZQ7WksYxcw_6thread(i64 24, i64 8)
          to label %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxNtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle10ThreadInitE3newCs1ZQ7WksYxcw_6thread.exit unwind label %cleanup.i14

cleanup.i14:                                      ; preds = %bb41
  %78 = landingpad { ptr, i32 }
          cleanup
  %79 = extractvalue { ptr, i32 } %78, 0
  %80 = extractvalue { ptr, i32 } %78, 1
  store ptr %79, ptr %4, align 8
  %81 = getelementptr inbounds i8, ptr %4, i64 8
  store i32 %80, ptr %81, align 8
; invoke core::ptr::drop_in_place::<std::thread::lifecycle::ThreadInit>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle10ThreadInitECs1ZQ7WksYxcw_6thread(ptr align 8 %_33) #22
          to label %bb3.i16 unwind label %terminate.i15

terminate.i15:                                    ; preds = %cleanup.i14
  %82 = landingpad { ptr, i32 }
          cleanup
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb3.i16:                                          ; preds = %cleanup.i14
  %83 = load ptr, ptr %4, align 8
  %84 = getelementptr inbounds i8, ptr %4, i64 8
  %85 = load i32, ptr %84, align 8
  %86 = insertvalue { ptr, i32 } poison, ptr %83, 0
  %87 = insertvalue { ptr, i32 } %86, i32 %85, 1
  br label %cleanup5.body17

_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxNtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle10ThreadInitE3newCs1ZQ7WksYxcw_6thread.exit: ; preds = %bb41
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2.i13, ptr align 8 %_33, i64 24, i1 false)
  br label %bb10

bb40:                                             ; preds = %bb39
  call void @llvm.trap()
  unreachable

bb10:                                             ; preds = %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxNtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle10ThreadInitE3newCs1ZQ7WksYxcw_6thread.exit
  %88 = load i64, ptr %stack_size1, align 8
; invoke std::sys::thread::unix::Thread::new
  %89 = invoke { i64, ptr } @_ZN3std3sys6thread4unix6Thread3new17ha3f46d5ce101487fE(i64 %88, ptr align 8 %_2.i13)
          to label %bb11 unwind label %cleanup5

bb11:                                             ; preds = %bb10
  %90 = extractvalue { i64, ptr } %89, 0
  %91 = extractvalue { i64, ptr } %89, 1
  store i64 %90, ptr %self, align 8
  %92 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %91, ptr %92, align 8
  %_98 = load i64, ptr %self, align 8
  %93 = getelementptr inbounds i8, ptr %self, i64 8
  %94 = load ptr, ptr %93, align 8
  %95 = trunc nuw i64 %_98 to i1
  br i1 %95, label %bb43, label %bb44

bb43:                                             ; preds = %bb11
  %96 = getelementptr inbounds i8, ptr %self, i64 8
  %e = load ptr, ptr %96, align 8
  %97 = getelementptr inbounds i8, ptr %_37, i64 8
  store ptr %e, ptr %97, align 8
  store i64 1, ptr %_37, align 8
  %98 = getelementptr inbounds i8, ptr %_37, i64 8
  %residual = load ptr, ptr %98, align 8
  %99 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %residual, ptr %99, align 8
  store ptr null, ptr %_0, align 8
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %my_packet)
          to label %bb13 unwind label %cleanup3

bb44:                                             ; preds = %bb11
  %100 = getelementptr inbounds i8, ptr %self, i64 8
  %v = load i64, ptr %100, align 8
  %101 = getelementptr inbounds i8, ptr %_37, i64 8
  store i64 %v, ptr %101, align 8
  store i64 0, ptr %_37, align 8
  %102 = getelementptr inbounds i8, ptr %_37, i64 8
  %val = load i64, ptr %102, align 8
  %_41 = load ptr, ptr %thread, align 8
  %_42 = load ptr, ptr %my_packet, align 8
  %103 = getelementptr inbounds i8, ptr %_36, i64 16
  store i64 %val, ptr %103, align 8
  store ptr %_41, ptr %_36, align 8
  %104 = getelementptr inbounds i8, ptr %_36, i64 8
  store ptr %_42, ptr %104, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_0, ptr align 8 %_36, i64 24, i1 false)
  br label %bb15

bb15:                                             ; preds = %bb14, %bb44
  ret void

bb13:                                             ; preds = %bb43
; invoke core::ptr::drop_in_place::<std::thread::thread::Thread>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %thread)
          to label %bb14 unwind label %cleanup

bb14:                                             ; preds = %bb13
  br label %bb15

bb16:                                             ; preds = %bb21, %bb22
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %my_packet) #22
          to label %bb24 unwind label %terminate

bb21:                                             ; preds = %bb22
; invoke core::ptr::drop_in_place::<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0EB1J_(ptr align 8 %rust_start) #22
          to label %bb16 unwind label %terminate

terminate:                                        ; preds = %bb28, %bb27, %bb25, %bb17, %bb23, %bb16, %bb21
  %105 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb23:                                             ; preds = %bb24
; invoke core::ptr::drop_in_place::<std::thread::spawnhook::ChildSpawnHooks>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook15ChildSpawnHooksECs1ZQ7WksYxcw_6thread(ptr align 8 %hooks) #22
          to label %bb17 unwind label %terminate

bb18:                                             ; preds = %bb25, %bb26
  %106 = load i8, ptr %_46, align 1
  %107 = trunc nuw i8 %106 to i1
  br i1 %107, label %bb27, label %bb19

bb25:                                             ; preds = %bb26
; invoke core::ptr::drop_in_place::<thread::main::{closure#0}>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCNvCs1ZQ7WksYxcw_6thread4main0EBK_(ptr align 8 %f) #22
          to label %bb18 unwind label %terminate

bb19:                                             ; preds = %bb27, %bb18
  %108 = load i8, ptr %_47, align 1
  %109 = trunc nuw i8 %108 to i1
  br i1 %109, label %bb28, label %bb20

bb27:                                             ; preds = %bb18
; invoke core::ptr::drop_in_place::<core::option::Option<alloc::sync::Arc<std::thread::scoped::ScopeData>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtCshQKOepsJxml_5alloc4sync3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataEEECs1ZQ7WksYxcw_6thread(ptr align 8 %scope_data) #22
          to label %bb19 unwind label %terminate

bb20:                                             ; preds = %bb28, %bb19
  %110 = load ptr, ptr %9, align 8
  %111 = getelementptr inbounds i8, ptr %9, i64 8
  %112 = load i32, ptr %111, align 8
  %113 = insertvalue { ptr, i32 } poison, ptr %110, 0
  %114 = insertvalue { ptr, i32 } %113, i32 %112, 1
  resume { ptr, i32 } %114

bb28:                                             ; preds = %bb19
; invoke core::ptr::drop_in_place::<core::option::Option<alloc::string::String>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionNtNtCshQKOepsJxml_5alloc6string6StringEECs1ZQ7WksYxcw_6thread(ptr align 8 %name) #22
          to label %bb20 unwind label %terminate

bb12:                                             ; No predecessors!
  unreachable
}

; core::sync::atomic::atomic_load::<usize>
; Function Attrs: inlinehint nonlazybind uwtable
define internal i64 @_RINvNtNtCslH02haMvknO_4core4sync6atomic11atomic_loadjECs1ZQ7WksYxcw_6thread(ptr %dst, i8 %order) unnamed_addr #1 {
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
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_9cd20c3e415f4d39f0ceb012cb758628, ptr inttoptr (i64 81 to ptr), ptr align 8 @alloc_961d418aac11e76e9307faf11b17fd21) #27
  unreachable

bb5:                                              ; preds = %start
  %1 = load atomic i64, ptr %dst acquire, align 8
  store i64 %1, ptr %_0, align 8
  br label %bb7

bb2:                                              ; preds = %start
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_96ab912d0054b46da785b206a96c9a45, ptr inttoptr (i64 99 to ptr), ptr align 8 @alloc_848439f66545cab3303228428017b23c) #27
  unreachable

bb4:                                              ; preds = %start
  %2 = load atomic i64, ptr %dst seq_cst, align 8
  store i64 %2, ptr %_0, align 8
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  %3 = load i64, ptr %_0, align 8
  ret i64 %3
}

; core::sync::atomic::atomic_store::<usize>
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RINvNtNtCslH02haMvknO_4core4sync6atomic12atomic_storejECs1ZQ7WksYxcw_6thread(ptr %dst, i64 %val, i8 %order) unnamed_addr #1 {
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
  store atomic i64 %val, ptr %dst monotonic, align 8
  br label %bb7

bb5:                                              ; preds = %start
  store atomic i64 %val, ptr %dst release, align 8
  br label %bb7

bb3:                                              ; preds = %start
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_bf39103a6db665396aab4632362d9353, ptr inttoptr (i64 85 to ptr), ptr align 8 @alloc_63e6fa47fa86635e6c569f70886339d1) #27
  unreachable

bb2:                                              ; preds = %start
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_00c0bce0fa6327f8ec8e69d6d765d508, ptr inttoptr (i64 101 to ptr), ptr align 8 @alloc_5db69d1c190c806d1f3be362cddf73a4) #27
  unreachable

bb4:                                              ; preds = %start
  store atomic i64 %val, ptr %dst seq_cst, align 8
  br label %bb7

bb7:                                              ; preds = %bb4, %bb5, %bb6
  ret void
}

; core::sync::atomic::atomic_compare_exchange::<usize>
; Function Attrs: inlinehint nonlazybind uwtable
define internal { i64, i64 } @_RINvNtNtCslH02haMvknO_4core4sync6atomic23atomic_compare_exchangejECs1ZQ7WksYxcw_6thread(ptr %dst, i64 %old, i64 %new, i8 %success, i8 %failure) unnamed_addr #1 {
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
  %1 = cmpxchg ptr %dst, i64 %old, i64 %new monotonic monotonic, align 8
  %2 = extractvalue { i64, i1 } %1, 0
  %3 = extractvalue { i64, i1 } %1, 1
  %4 = zext i1 %3 to i8
  store i64 %2, ptr %_8, align 8
  %5 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %4, ptr %5, align 8
  br label %bb25

bb23:                                             ; preds = %bb2
  %6 = cmpxchg ptr %dst, i64 %old, i64 %new monotonic acquire, align 8
  %7 = extractvalue { i64, i1 } %6, 0
  %8 = extractvalue { i64, i1 } %6, 1
  %9 = zext i1 %8 to i8
  store i64 %7, ptr %_8, align 8
  %10 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %9, ptr %10, align 8
  br label %bb25

bb22:                                             ; preds = %bb2
  %11 = cmpxchg ptr %dst, i64 %old, i64 %new monotonic seq_cst, align 8
  %12 = extractvalue { i64, i1 } %11, 0
  %13 = extractvalue { i64, i1 } %11, 1
  %14 = zext i1 %13 to i8
  store i64 %12, ptr %_8, align 8
  %15 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %14, ptr %15, align 8
  br label %bb25

bb25:                                             ; preds = %bb10, %bb11, %bb12, %bb13, %bb14, %bb15, %bb19, %bb20, %bb21, %bb16, %bb17, %bb18, %bb22, %bb23, %bb24
  %val = load i64, ptr %_8, align 8
  %16 = getelementptr inbounds i8, ptr %_8, i64 8
  %17 = load i8, ptr %16, align 8
  %ok = trunc nuw i8 %17 to i1
  br i1 %ok, label %bb26, label %bb27

bb18:                                             ; preds = %bb4
  %18 = cmpxchg ptr %dst, i64 %old, i64 %new release monotonic, align 8
  %19 = extractvalue { i64, i1 } %18, 0
  %20 = extractvalue { i64, i1 } %18, 1
  %21 = zext i1 %20 to i8
  store i64 %19, ptr %_8, align 8
  %22 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %21, ptr %22, align 8
  br label %bb25

bb17:                                             ; preds = %bb4
  %23 = cmpxchg ptr %dst, i64 %old, i64 %new release acquire, align 8
  %24 = extractvalue { i64, i1 } %23, 0
  %25 = extractvalue { i64, i1 } %23, 1
  %26 = zext i1 %25 to i8
  store i64 %24, ptr %_8, align 8
  %27 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %26, ptr %27, align 8
  br label %bb25

bb16:                                             ; preds = %bb4
  %28 = cmpxchg ptr %dst, i64 %old, i64 %new release seq_cst, align 8
  %29 = extractvalue { i64, i1 } %28, 0
  %30 = extractvalue { i64, i1 } %28, 1
  %31 = zext i1 %30 to i8
  store i64 %29, ptr %_8, align 8
  %32 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %31, ptr %32, align 8
  br label %bb25

bb21:                                             ; preds = %bb3
  %33 = cmpxchg ptr %dst, i64 %old, i64 %new acquire monotonic, align 8
  %34 = extractvalue { i64, i1 } %33, 0
  %35 = extractvalue { i64, i1 } %33, 1
  %36 = zext i1 %35 to i8
  store i64 %34, ptr %_8, align 8
  %37 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %36, ptr %37, align 8
  br label %bb25

bb20:                                             ; preds = %bb3
  %38 = cmpxchg ptr %dst, i64 %old, i64 %new acquire acquire, align 8
  %39 = extractvalue { i64, i1 } %38, 0
  %40 = extractvalue { i64, i1 } %38, 1
  %41 = zext i1 %40 to i8
  store i64 %39, ptr %_8, align 8
  %42 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %41, ptr %42, align 8
  br label %bb25

bb19:                                             ; preds = %bb3
  %43 = cmpxchg ptr %dst, i64 %old, i64 %new acquire seq_cst, align 8
  %44 = extractvalue { i64, i1 } %43, 0
  %45 = extractvalue { i64, i1 } %43, 1
  %46 = zext i1 %45 to i8
  store i64 %44, ptr %_8, align 8
  %47 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %46, ptr %47, align 8
  br label %bb25

bb15:                                             ; preds = %bb5
  %48 = cmpxchg ptr %dst, i64 %old, i64 %new acq_rel monotonic, align 8
  %49 = extractvalue { i64, i1 } %48, 0
  %50 = extractvalue { i64, i1 } %48, 1
  %51 = zext i1 %50 to i8
  store i64 %49, ptr %_8, align 8
  %52 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %51, ptr %52, align 8
  br label %bb25

bb14:                                             ; preds = %bb5
  %53 = cmpxchg ptr %dst, i64 %old, i64 %new acq_rel acquire, align 8
  %54 = extractvalue { i64, i1 } %53, 0
  %55 = extractvalue { i64, i1 } %53, 1
  %56 = zext i1 %55 to i8
  store i64 %54, ptr %_8, align 8
  %57 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %56, ptr %57, align 8
  br label %bb25

bb13:                                             ; preds = %bb5
  %58 = cmpxchg ptr %dst, i64 %old, i64 %new acq_rel seq_cst, align 8
  %59 = extractvalue { i64, i1 } %58, 0
  %60 = extractvalue { i64, i1 } %58, 1
  %61 = zext i1 %60 to i8
  store i64 %59, ptr %_8, align 8
  %62 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %61, ptr %62, align 8
  br label %bb25

bb12:                                             ; preds = %bb6
  %63 = cmpxchg ptr %dst, i64 %old, i64 %new seq_cst monotonic, align 8
  %64 = extractvalue { i64, i1 } %63, 0
  %65 = extractvalue { i64, i1 } %63, 1
  %66 = zext i1 %65 to i8
  store i64 %64, ptr %_8, align 8
  %67 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %66, ptr %67, align 8
  br label %bb25

bb11:                                             ; preds = %bb6
  %68 = cmpxchg ptr %dst, i64 %old, i64 %new seq_cst acquire, align 8
  %69 = extractvalue { i64, i1 } %68, 0
  %70 = extractvalue { i64, i1 } %68, 1
  %71 = zext i1 %70 to i8
  store i64 %69, ptr %_8, align 8
  %72 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %71, ptr %72, align 8
  br label %bb25

bb10:                                             ; preds = %bb6
  %73 = cmpxchg ptr %dst, i64 %old, i64 %new seq_cst seq_cst, align 8
  %74 = extractvalue { i64, i1 } %73, 0
  %75 = extractvalue { i64, i1 } %73, 1
  %76 = zext i1 %75 to i8
  store i64 %74, ptr %_8, align 8
  %77 = getelementptr inbounds i8, ptr %_8, i64 8
  store i8 %76, ptr %77, align 8
  br label %bb25

bb27:                                             ; preds = %bb25
  %78 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %val, ptr %78, align 8
  store i64 1, ptr %_0, align 8
  br label %bb28

bb26:                                             ; preds = %bb25
  %79 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %val, ptr %79, align 8
  store i64 0, ptr %_0, align 8
  br label %bb28

bb28:                                             ; preds = %bb26, %bb27
  %80 = load i64, ptr %_0, align 8
  %81 = getelementptr inbounds i8, ptr %_0, i64 8
  %82 = load i64, ptr %81, align 8
  %83 = insertvalue { i64, i64 } poison, i64 %80, 0
  %84 = insertvalue { i64, i64 } %83, i64 %82, 1
  ret { i64, i64 } %84

bb8:                                              ; preds = %bb1
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_5a43f8d94dd4505c1dba43832ce73af8, ptr inttoptr (i64 105 to ptr), ptr align 8 @alloc_8d2b0abefdf7931aa4c0ed4b0e1d7f99) #27
  unreachable

bb9:                                              ; preds = %bb1
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_7adef5546d83b439c7829602020737c6, ptr inttoptr (i64 123 to ptr), ptr align 8 @alloc_33ad646fd40017a51d91e987c4b89149) #27
  unreachable
}

; std::io::error::repr_bitpacked::decode_repr::<alloc::boxed::Box<std::io::error::Custom>, <std::io::error::repr_bitpacked::Repr as core::ops::drop::Drop>::drop::{closure#0}>
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RINvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked11decode_reprINtNtCshQKOepsJxml_5alloc5boxed3BoxNtB4_6CustomENCNvXs1_B2_NtB2_4ReprNtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0ECs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_0, ptr %ptr) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [16 x i8], align 8
  %_22 = alloca [1 x i8], align 1
  %self = alloca [1 x i8], align 1
  store i8 1, ptr %_22, align 1
  %bits = ptrtoint ptr %ptr to i64
  %_5 = and i64 %bits, 3
  switch i64 %_5, label %bb1 [
    i64 2, label %bb5
    i64 3, label %bb4
    i64 0, label %bb3
    i64 1, label %bb2
  ]

bb1:                                              ; preds = %start
; invoke core::panicking::panic
  invoke void @_ZN4core9panicking5panic17h40aea00c5b72b770E(ptr align 1 @alloc_a500d906b91607583596fa15e63c2ada, i64 40, ptr align 8 @alloc_7118ff5c29e47d2e0ded10cdb2c49d29) #23
          to label %unreachable unwind label %cleanup

bb5:                                              ; preds = %start
  %_7 = ashr i64 %bits, 32
  %code = trunc i64 %_7 to i32
  %2 = getelementptr inbounds i8, ptr %_0, i64 4
  store i32 %code, ptr %2, align 4
  store i8 0, ptr %_0, align 8
  br label %bb16

bb4:                                              ; preds = %start
  %_10 = lshr i64 %bits, 32
  %kind_bits = trunc i64 %_10 to i32
; invoke std::io::error::repr_bitpacked::kind_from_prim
  %3 = invoke i8 @_RNvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked14kind_from_primCs1ZQ7WksYxcw_6thread(i32 %kind_bits)
          to label %bb6 unwind label %cleanup

bb3:                                              ; preds = %start
  %4 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %ptr, ptr %4, align 8
  store i8 2, ptr %_0, align 8
  br label %bb16

bb2:                                              ; preds = %start
  %5 = getelementptr i8, ptr %ptr, i64 -1
  store ptr %5, ptr %0, align 8
  %_35 = load ptr, ptr %0, align 8
  store i8 0, ptr %_22, align 1
; invoke <std::io::error::repr_bitpacked::Repr as core::ops::drop::Drop>::drop::{closure#0}
  %_18 = invoke align 8 ptr @_RNCNvXs1_NtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpackedNtB7_4ReprNtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0Cs1ZQ7WksYxcw_6thread(ptr %_35)
          to label %bb7 unwind label %cleanup

bb16:                                             ; preds = %bb3, %bb14, %bb5
  br label %bb8

bb11:                                             ; preds = %cleanup
  %6 = load i8, ptr %_22, align 1
  %7 = trunc nuw i8 %6 to i1
  br i1 %7, label %bb10, label %bb9

cleanup:                                          ; preds = %bb1, %bb2, %bb4
  %8 = landingpad { ptr, i32 }
          cleanup
  %9 = extractvalue { ptr, i32 } %8, 0
  %10 = extractvalue { ptr, i32 } %8, 1
  store ptr %9, ptr %1, align 8
  %11 = getelementptr inbounds i8, ptr %1, i64 8
  store i32 %10, ptr %11, align 8
  br label %bb11

bb6:                                              ; preds = %bb4
  store i8 %3, ptr %self, align 1
  %12 = load i8, ptr %self, align 1
  %13 = icmp eq i8 %12, 42
  %_24 = select i1 %13, i64 0, i64 1
  %14 = trunc nuw i64 %_24 to i1
  br i1 %14, label %bb14, label %bb13

bb14:                                             ; preds = %bb6
  %kind = load i8, ptr %self, align 1
  %15 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 %kind, ptr %15, align 1
  store i8 1, ptr %_0, align 8
  br label %bb16

bb13:                                             ; preds = %bb6
; call core::hint::unreachable_unchecked::precondition_check
  call void @_RNvNvNtCslH02haMvknO_4core4hint21unreachable_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr align 8 @alloc_81406bd1d369de0aa08679b6b63c1558) #26
  br label %bb12

bb12:                                             ; preds = %bb13
  unreachable

bb8:                                              ; preds = %bb7, %bb16
  ret void

bb7:                                              ; preds = %bb2
  %16 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %_18, ptr %16, align 8
  store i8 3, ptr %_0, align 8
  br label %bb8

unreachable:                                      ; preds = %bb1
  unreachable

bb9:                                              ; preds = %bb10, %bb11
  %17 = load ptr, ptr %1, align 8
  %18 = getelementptr inbounds i8, ptr %1, i64 8
  %19 = load i32, ptr %18, align 8
  %20 = insertvalue { ptr, i32 } poison, ptr %17, 0
  %21 = insertvalue { ptr, i32 } %20, i32 %19, 1
  resume { ptr, i32 } %21

bb10:                                             ; preds = %bb11
  br label %bb9
}

; std::io::error::repr_bitpacked::decode_repr::<&std::io::error::Custom, <std::io::error::repr_bitpacked::Repr>::data::{closure#0}>
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RINvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked11decode_reprRNtB4_6CustomNCNvMs0_B2_NtB2_4Repr4data0ECs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_0, ptr %ptr) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [16 x i8], align 8
  %_22 = alloca [1 x i8], align 1
  %self = alloca [1 x i8], align 1
  store i8 1, ptr %_22, align 1
  %bits = ptrtoint ptr %ptr to i64
  %_5 = and i64 %bits, 3
  switch i64 %_5, label %bb1 [
    i64 2, label %bb5
    i64 3, label %bb4
    i64 0, label %bb3
    i64 1, label %bb2
  ]

bb1:                                              ; preds = %start
; invoke core::panicking::panic
  invoke void @_ZN4core9panicking5panic17h40aea00c5b72b770E(ptr align 1 @alloc_a500d906b91607583596fa15e63c2ada, i64 40, ptr align 8 @alloc_7118ff5c29e47d2e0ded10cdb2c49d29) #23
          to label %unreachable unwind label %cleanup

bb5:                                              ; preds = %start
  %_7 = ashr i64 %bits, 32
  %code = trunc i64 %_7 to i32
  %2 = getelementptr inbounds i8, ptr %_0, i64 4
  store i32 %code, ptr %2, align 4
  store i8 0, ptr %_0, align 8
  br label %bb16

bb4:                                              ; preds = %start
  %_10 = lshr i64 %bits, 32
  %kind_bits = trunc i64 %_10 to i32
; invoke std::io::error::repr_bitpacked::kind_from_prim
  %3 = invoke i8 @_RNvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked14kind_from_primCs1ZQ7WksYxcw_6thread(i32 %kind_bits)
          to label %bb6 unwind label %cleanup

bb3:                                              ; preds = %start
  %4 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %ptr, ptr %4, align 8
  store i8 2, ptr %_0, align 8
  br label %bb16

bb2:                                              ; preds = %start
  %5 = getelementptr i8, ptr %ptr, i64 -1
  store ptr %5, ptr %0, align 8
  %_35 = load ptr, ptr %0, align 8
  store i8 0, ptr %_22, align 1
; invoke <std::io::error::repr_bitpacked::Repr>::data::{closure#0}
  %_18 = invoke align 8 ptr @_RNCNvMs0_NtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpackedNtB7_4Repr4data0Cs1ZQ7WksYxcw_6thread(ptr %_35)
          to label %bb7 unwind label %cleanup

bb16:                                             ; preds = %bb3, %bb14, %bb5
  br label %bb8

bb11:                                             ; preds = %cleanup
  %6 = load i8, ptr %_22, align 1
  %7 = trunc nuw i8 %6 to i1
  br i1 %7, label %bb10, label %bb9

cleanup:                                          ; preds = %bb1, %bb2, %bb4
  %8 = landingpad { ptr, i32 }
          cleanup
  %9 = extractvalue { ptr, i32 } %8, 0
  %10 = extractvalue { ptr, i32 } %8, 1
  store ptr %9, ptr %1, align 8
  %11 = getelementptr inbounds i8, ptr %1, i64 8
  store i32 %10, ptr %11, align 8
  br label %bb11

bb6:                                              ; preds = %bb4
  store i8 %3, ptr %self, align 1
  %12 = load i8, ptr %self, align 1
  %13 = icmp eq i8 %12, 42
  %_24 = select i1 %13, i64 0, i64 1
  %14 = trunc nuw i64 %_24 to i1
  br i1 %14, label %bb14, label %bb13

bb14:                                             ; preds = %bb6
  %kind = load i8, ptr %self, align 1
  %15 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 %kind, ptr %15, align 1
  store i8 1, ptr %_0, align 8
  br label %bb16

bb13:                                             ; preds = %bb6
; call core::hint::unreachable_unchecked::precondition_check
  call void @_RNvNvNtCslH02haMvknO_4core4hint21unreachable_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr align 8 @alloc_81406bd1d369de0aa08679b6b63c1558) #26
  br label %bb12

bb12:                                             ; preds = %bb13
  unreachable

bb8:                                              ; preds = %bb7, %bb16
  ret void

bb7:                                              ; preds = %bb2
  %16 = getelementptr inbounds i8, ptr %_0, i64 8
  store ptr %_18, ptr %16, align 8
  store i8 3, ptr %_0, align 8
  br label %bb8

unreachable:                                      ; preds = %bb1
  unreachable

bb9:                                              ; preds = %bb10, %bb11
  %17 = load ptr, ptr %1, align 8
  %18 = getelementptr inbounds i8, ptr %1, i64 8
  %19 = load i32, ptr %18, align 8
  %20 = insertvalue { ptr, i32 } poison, ptr %17, 0
  %21 = insertvalue { ptr, i32 } %20, i32 %19, 1
  resume { ptr, i32 } %21

bb10:                                             ; preds = %bb11
  br label %bb9
}

; std::panicking::catch_unwind::do_call::<core::panic::unwind_safe::AssertUnwindSafe<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}>, ()>
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind7do_callINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNCINvNtNtB6_6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00EuEB2L_(ptr %data) unnamed_addr #1 {
start:
  %f = alloca [40 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %f, ptr align 8 %data, i64 40, i1 false)
; call <core::panic::unwind_safe::AssertUnwindSafe<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}> as core::ops::function::FnOnce<()>>::call_once
  call void @_RNvXsl_NtNtCslH02haMvknO_4core5panic11unwind_safeINtB5_16AssertUnwindSafeNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00EINtNtNtB9_3ops8function6FnOnceuE9call_onceB2e_(ptr align 8 %f) #25
  ret void
}

; std::panicking::catch_unwind::do_call::<core::panic::unwind_safe::AssertUnwindSafe<<std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0}>, ()>
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind7do_callINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNvXs0_NtNtB6_6thread9lifecycleINtB23_6PacketuENtNtNtB11_3ops4drop4Drop4drop0EuECs1ZQ7WksYxcw_6thread(ptr %data) unnamed_addr #1 {
start:
  %f = load ptr, ptr %data, align 8
; call <core::panic::unwind_safe::AssertUnwindSafe<<std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0}> as core::ops::function::FnOnce<()>>::call_once
  call void @_RNvXsl_NtNtCslH02haMvknO_4core5panic11unwind_safeINtB5_16AssertUnwindSafeNCNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB1h_6PacketuENtNtNtB9_3ops4drop4Drop4drop0EINtNtB2e_8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr align 8 %f) #25
  ret void
}

; std::panicking::catch_unwind::do_catch::<core::panic::unwind_safe::AssertUnwindSafe<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}>, ()>
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind8do_catchINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNCINvNtNtB6_6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00EuEB2M_(ptr %data, ptr %payload) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
; invoke std::panicking::catch_unwind::cleanup
  %0 = invoke { ptr, ptr } @_ZN3std9panicking12catch_unwind7cleanup17h555328e3add0da04E(ptr %payload)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_cannot_unwind
  call void @_ZN4core9panicking19panic_cannot_unwind17h85c6e55646eb04d5E() #24
  unreachable

bb1:                                              ; preds = %start
  %obj.0 = extractvalue { ptr, ptr } %0, 0
  %obj.1 = extractvalue { ptr, ptr } %0, 1
  store ptr %obj.0, ptr %data, align 8
  %2 = getelementptr inbounds i8, ptr %data, i64 8
  store ptr %obj.1, ptr %2, align 8
  ret void
}

; std::panicking::catch_unwind::do_catch::<core::panic::unwind_safe::AssertUnwindSafe<<std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0}>, ()>
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind8do_catchINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNvXs0_NtNtB6_6thread9lifecycleINtB24_6PacketuENtNtNtB12_3ops4drop4Drop4drop0EuECs1ZQ7WksYxcw_6thread(ptr %data, ptr %payload) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
; invoke std::panicking::catch_unwind::cleanup
  %0 = invoke { ptr, ptr } @_ZN3std9panicking12catch_unwind7cleanup17h555328e3add0da04E(ptr %payload)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_cannot_unwind
  call void @_ZN4core9panicking19panic_cannot_unwind17h85c6e55646eb04d5E() #24
  unreachable

bb1:                                              ; preds = %start
  %obj.0 = extractvalue { ptr, ptr } %0, 0
  %obj.1 = extractvalue { ptr, ptr } %0, 1
  store ptr %obj.0, ptr %data, align 8
  %2 = getelementptr inbounds i8, ptr %data, i64 8
  store ptr %obj.1, ptr %2, align 8
  ret void
}

; std::rt::lang_start::<()>::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal i32 @_RNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0Cs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #1 {
start:
  %_4 = load ptr, ptr %_1, align 8
; call std::sys::backtrace::__rust_begin_short_backtrace::<fn(), ()>
  call void @_RINvNtNtCs7dz5ZklJ0d7_3std3sys9backtrace28___rust_begin_short_backtraceFEuuECs1ZQ7WksYxcw_6thread(ptr %_4) #28
; call <() as std::process::Termination>::report
  %self = call i8 @_RNvXsZ_NtCs7dz5ZklJ0d7_3std7processuNtB5_11Termination6reportCs1ZQ7WksYxcw_6thread() #25
  %_0 = zext i8 %self to i32
  ret i32 %_0
}

; std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal i64 @_RNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uE0B12_() unnamed_addr #1 {
start:
  %_13 = alloca [24 x i8], align 8
  %x = alloca [24 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %self = alloca [16 x i8], align 8
  %amt = alloca [8 x i8], align 8
; call core::sync::atomic::atomic_load::<usize>
  %n = call i64 @_RINvNtNtCslH02haMvknO_4core4sync6atomic11atomic_loadjECs1ZQ7WksYxcw_6thread(ptr @"_ZN3std6thread9lifecycle15spawn_unchecked28_$u7b$$u7b$closure$u7d$$u7d$3MIN17h6917710d48f96506E", i8 0) #25
  %0 = icmp eq i64 %n, 0
  br i1 %0, label %bb2, label %bb1

bb2:                                              ; preds = %start
; call std::env::var_os::<&str>
  call void @_RINvNtCs7dz5ZklJ0d7_3std3env6var_osReECs1ZQ7WksYxcw_6thread(ptr sret([24 x i8]) align 8 %self1, ptr align 1 @alloc_7a0078e56453c84a4274ce689b2bb39a, i64 14)
  %1 = load i64, ptr %self1, align 8
  %2 = icmp eq i64 %1, -9223372036854775808
  %_11 = select i1 %2, i64 0, i64 1
  %3 = trunc nuw i64 %_11 to i1
  br i1 %3, label %bb8, label %bb7

bb1:                                              ; preds = %start
  %4 = sub i64 %n, 1
  store i64 %4, ptr %amt, align 8
  br label %bb4

bb8:                                              ; preds = %bb2
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %x, ptr align 8 %self1, i64 24, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_13, ptr align 8 %x, i64 24, i1 false)
; call std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#0}::{closure#0}
  %5 = call { i64, i64 } @_RNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uE00B14_(ptr align 8 %_13) #25
  %6 = extractvalue { i64, i64 } %5, 0
  %7 = extractvalue { i64, i64 } %5, 1
  store i64 %6, ptr %self, align 8
  %8 = getelementptr inbounds i8, ptr %self, i64 8
  store i64 %7, ptr %8, align 8
  %_14 = load i64, ptr %self, align 8
  %9 = getelementptr inbounds i8, ptr %self, i64 8
  %10 = load i64, ptr %9, align 8
  %11 = trunc nuw i64 %_14 to i1
  br i1 %11, label %bb12, label %bb11

bb7:                                              ; preds = %bb2
  %12 = load i64, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %13 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store i64 %12, ptr %self, align 8
  %14 = getelementptr inbounds i8, ptr %self, i64 8
  store i64 %13, ptr %14, align 8
  br label %bb11

bb11:                                             ; preds = %bb8, %bb7
  store i64 2097152, ptr %amt, align 8
  br label %bb10

bb12:                                             ; preds = %bb8
  %15 = getelementptr inbounds i8, ptr %self, i64 8
  %16 = load i64, ptr %15, align 8
  store i64 %16, ptr %amt, align 8
  br label %bb10

bb10:                                             ; preds = %bb12, %bb11
  %_7 = load i64, ptr %amt, align 8
  %val = add i64 %_7, 1
; call core::sync::atomic::atomic_store::<usize>
  call void @_RINvNtNtCslH02haMvknO_4core4sync6atomic12atomic_storejECs1ZQ7WksYxcw_6thread(ptr @"_ZN3std6thread9lifecycle15spawn_unchecked28_$u7b$$u7b$closure$u7d$$u7d$3MIN17h6917710d48f96506E", i64 %val, i8 0) #25
  br label %bb4

bb4:                                              ; preds = %bb1, %bb10
  %17 = load i64, ptr %amt, align 8
  ret i64 %17

bb6:                                              ; No predecessors!
  unreachable
}

; std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#1}
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0B12_(ptr align 8 %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %1 = alloca [4 x i8], align 4
  %_20 = alloca [40 x i8], align 8
  %data = alloca [40 x i8], align 8
  %this = alloca [8 x i8], align 8
  %_12 = alloca [1 x i8], align 1
  %_x = alloca [8 x i8], align 8
  %_7 = alloca [24 x i8], align 8
  %_6 = alloca [40 x i8], align 8
  %f = alloca [40 x i8], align 8
  %try_result = alloca [16 x i8], align 8
  store i8 1, ptr %_12, align 1
  %2 = getelementptr inbounds i8, ptr %_1, i64 40
  %self = load ptr, ptr %2, align 8
  store ptr %self, ptr %this, align 8
  %f1 = load ptr, ptr %this, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_6, ptr align 8 %_1, i64 32, i1 false)
  %3 = getelementptr inbounds i8, ptr %_6, i64 32
  store ptr %f1, ptr %3, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %f, ptr align 8 %_6, i64 40, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_20, ptr align 8 %f, i64 40, i1 false)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %data, ptr align 8 %_20, i64 40, i1 false)
  %4 = call i32 @__rust_try(ptr @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind7do_callINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNCINvNtNtB6_6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00EuEB2L_, ptr %data, ptr @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind8do_catchINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNCINvNtNtB6_6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00EuEB2M_)
  store i32 %4, ptr %1, align 4
  %_24 = load i32, ptr %1, align 4
  %_23 = icmp eq i32 %_24, 0
  br i1 %_23, label %bb8, label %bb9

bb9:                                              ; preds = %start
  %slot.0 = load ptr, ptr %data, align 8
  %5 = getelementptr inbounds i8, ptr %data, i64 8
  %slot.1 = load ptr, ptr %5, align 8
  store ptr %slot.0, ptr %try_result, align 8
  %6 = getelementptr inbounds i8, ptr %try_result, i64 8
  store ptr %slot.1, ptr %6, align 8
  br label %bb10

bb8:                                              ; preds = %start
  store ptr null, ptr %try_result, align 8
  br label %bb10

bb10:                                             ; preds = %bb8, %bb9
  %7 = load ptr, ptr %try_result, align 8
  %8 = getelementptr inbounds i8, ptr %try_result, i64 8
  %9 = load ptr, ptr %8, align 8
  %10 = getelementptr inbounds i8, ptr %_7, i64 8
  store ptr %7, ptr %10, align 8
  %11 = getelementptr inbounds i8, ptr %10, i64 8
  store ptr %9, ptr %11, align 8
  store i64 1, ptr %_7, align 8
  %12 = getelementptr inbounds i8, ptr %_1, i64 32
  %_30 = load ptr, ptr %12, align 8
  %13 = getelementptr inbounds i8, ptr %_30, i64 16
  %_31 = getelementptr inbounds i8, ptr %13, i64 8
; invoke core::ptr::drop_in_place::<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_31)
          to label %bb1 unwind label %cleanup

bb2:                                              ; preds = %cleanup
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_31, ptr align 8 %_7, i64 24, i1 false)
  br label %bb4

cleanup:                                          ; preds = %bb10
  %14 = landingpad { ptr, i32 }
          cleanup
  %15 = extractvalue { ptr, i32 } %14, 0
  %16 = extractvalue { ptr, i32 } %14, 1
  store ptr %15, ptr %0, align 8
  %17 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %16, ptr %17, align 8
  br label %bb2

bb1:                                              ; preds = %bb10
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_31, ptr align 8 %_7, i64 24, i1 false)
  store i8 0, ptr %_12, align 1
  %18 = getelementptr inbounds i8, ptr %_1, i64 32
  %19 = load ptr, ptr %18, align 8
  store ptr %19, ptr %_x, align 8
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_x)
          to label %bb11 unwind label %cleanup2

bb4:                                              ; preds = %bb2, %cleanup2
  %20 = load i8, ptr %_12, align 1
  %21 = trunc nuw i8 %20 to i1
  br i1 %21, label %bb5, label %bb3

cleanup2:                                         ; preds = %bb1
  %22 = landingpad { ptr, i32 }
          cleanup
  %23 = extractvalue { ptr, i32 } %22, 0
  %24 = extractvalue { ptr, i32 } %22, 1
  store ptr %23, ptr %0, align 8
  %25 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %24, ptr %25, align 8
  br label %bb4

bb11:                                             ; preds = %bb1
  ret void

bb3:                                              ; preds = %bb5, %bb4
  %26 = load ptr, ptr %0, align 8
  %27 = getelementptr inbounds i8, ptr %0, i64 8
  %28 = load i32, ptr %27, align 8
  %29 = insertvalue { ptr, i32 } poison, ptr %26, 0
  %30 = insertvalue { ptr, i32 } %29, i32 %28, 1
  resume { ptr, i32 } %30

bb5:                                              ; preds = %bb4
  %31 = getelementptr inbounds i8, ptr %_1, i64 32
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %31) #22
          to label %bb3 unwind label %terminate

terminate:                                        ; preds = %bb5
  %32 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable
}

; std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#0}::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal { i64, i64 } @_RNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uE00B14_(ptr align 8 %s) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %self2 = alloca [16 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %self = alloca [16 x i8], align 8
  %_0 = alloca [16 x i8], align 8
  %1 = getelementptr inbounds i8, ptr %s, i64 8
  %_11 = load ptr, ptr %1, align 8
  %2 = getelementptr inbounds i8, ptr %s, i64 16
  %len = load i64, ptr %2, align 8
  br label %bb4

bb4:                                              ; preds = %start
; call core::slice::raw::from_raw_parts::precondition_check
  call void @_RNvNvNtNtCslH02haMvknO_4core5slice3raw14from_raw_parts18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %_11, i64 1, i64 1, i64 %len, ptr align 8 @alloc_13855f8a42a7877d38037b73dd5bb091) #26
  br label %bb6

bb6:                                              ; preds = %bb4
; invoke core::str::converts::from_utf8
  invoke void @_ZN4core3str8converts9from_utf817hd4454ac14cbbb790E(ptr sret([24 x i8]) align 8 %self1, ptr align 1 %_11, i64 %len)
          to label %bb7 unwind label %cleanup

bb2:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<std::ffi::os_str::OsString>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std3ffi6os_str8OsStringECs1ZQ7WksYxcw_6thread(ptr align 8 %s) #22
          to label %bb3 unwind label %terminate

cleanup:                                          ; preds = %bb10, %bb6
  %3 = landingpad { ptr, i32 }
          cleanup
  %4 = extractvalue { ptr, i32 } %3, 0
  %5 = extractvalue { ptr, i32 } %3, 1
  store ptr %4, ptr %0, align 8
  %6 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %5, ptr %6, align 8
  br label %bb2

bb7:                                              ; preds = %bb6
  %_21 = load i64, ptr %self1, align 8
  %7 = trunc nuw i64 %_21 to i1
  br i1 %7, label %bb9, label %bb10

bb9:                                              ; preds = %bb7
  %8 = load ptr, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %9 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store ptr %8, ptr %self, align 8
  %10 = getelementptr inbounds i8, ptr %self, i64 8
  store i64 %9, ptr %10, align 8
  %11 = load i64, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %12 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store i64 %11, ptr %_0, align 8
  %13 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %12, ptr %13, align 8
  br label %bb11

bb10:                                             ; preds = %bb7
  %14 = getelementptr inbounds i8, ptr %self1, i64 8
  %x.0 = load ptr, ptr %14, align 8
  %15 = getelementptr inbounds i8, ptr %14, i64 8
  %x.1 = load i64, ptr %15, align 8
  store ptr %x.0, ptr %self, align 8
  %16 = getelementptr inbounds i8, ptr %self, i64 8
  store i64 %x.1, ptr %16, align 8
  %x.03 = load ptr, ptr %self, align 8
  %17 = getelementptr inbounds i8, ptr %self, i64 8
  %x.14 = load i64, ptr %17, align 8
; invoke <usize>::from_ascii_radix
  invoke void @_RNvMsv_NtCslH02haMvknO_4core3numj16from_ascii_radixCs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %self2, ptr align 1 %x.03, i64 %x.14, i32 10)
          to label %bb12 unwind label %cleanup

bb12:                                             ; preds = %bb10
  %18 = load i8, ptr %self2, align 8
  %19 = trunc nuw i8 %18 to i1
  %_26 = zext i1 %19 to i64
  %20 = trunc nuw i64 %_26 to i1
  br i1 %20, label %bb13, label %bb14

bb13:                                             ; preds = %bb12
  %21 = load i64, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %22 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store i64 %21, ptr %_0, align 8
  %23 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %22, ptr %23, align 8
  br label %bb15

bb14:                                             ; preds = %bb12
  %24 = getelementptr inbounds i8, ptr %self2, i64 8
  %x = load i64, ptr %24, align 8
  %25 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %x, ptr %25, align 8
  store i64 1, ptr %_0, align 8
  br label %bb15

bb15:                                             ; preds = %bb13, %bb14
  br label %bb11

bb11:                                             ; preds = %bb9, %bb15
; call core::ptr::drop_in_place::<std::ffi::os_str::OsString>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std3ffi6os_str8OsStringECs1ZQ7WksYxcw_6thread(ptr align 8 %s)
  %26 = load i64, ptr %_0, align 8
  %27 = getelementptr inbounds i8, ptr %_0, i64 8
  %28 = load i64, ptr %27, align 8
  %29 = insertvalue { i64, i64 } poison, i64 %26, 0
  %30 = insertvalue { i64, i64 } %29, i64 %28, 1
  ret { i64, i64 } %30

bb8:                                              ; No predecessors!
  unreachable

terminate:                                        ; preds = %bb2
  %31 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb3:                                              ; preds = %bb2
  %32 = load ptr, ptr %0, align 8
  %33 = getelementptr inbounds i8, ptr %0, i64 8
  %34 = load i32, ptr %33, align 8
  %35 = insertvalue { ptr, i32 } poison, ptr %32, 0
  %36 = insertvalue { ptr, i32 } %35, i32 %34, 1
  resume { ptr, i32 } %36
}

; std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00B14_(ptr align 8 %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_5 = alloca [1 x i8], align 1
  %_3 = alloca [32 x i8], align 8
  store i8 1, ptr %_5, align 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_3, ptr align 8 %_1, i64 32, i1 false)
; invoke std::sys::backtrace::__rust_begin_short_backtrace::<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}::{closure#0}, ()>
  invoke void @_RINvNtNtCs7dz5ZklJ0d7_3std3sys9backtrace28___rust_begin_short_backtraceNCNCNCINvNtNtB6_6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_000uEB1Z_(ptr align 8 %_3)
          to label %bb1 unwind label %cleanup

bb5:                                              ; preds = %cleanup
  %1 = load i8, ptr %_5, align 1
  %2 = trunc nuw i8 %1 to i1
  br i1 %2, label %bb4, label %bb3

cleanup:                                          ; preds = %bb1, %start
  %3 = landingpad { ptr, i32 }
          cleanup
  %4 = extractvalue { ptr, i32 } %3, 0
  %5 = extractvalue { ptr, i32 } %3, 1
  store ptr %4, ptr %0, align 8
  %6 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %5, ptr %6, align 8
  br label %bb5

bb1:                                              ; preds = %start
  store i8 0, ptr %_5, align 1
  %7 = getelementptr inbounds i8, ptr %_1, i64 32
  %_4 = load ptr, ptr %7, align 8
; invoke std::sys::backtrace::__rust_begin_short_backtrace::<thread::main::{closure#0}, ()>
  invoke void @_RINvNtNtCs7dz5ZklJ0d7_3std3sys9backtrace28___rust_begin_short_backtraceNCNvCs1ZQ7WksYxcw_6thread4main0uEB1b_(ptr %_4)
          to label %bb2 unwind label %cleanup

bb2:                                              ; preds = %bb1
  ret void

bb3:                                              ; preds = %bb4, %bb5
  %8 = load ptr, ptr %0, align 8
  %9 = getelementptr inbounds i8, ptr %0, i64 8
  %10 = load i32, ptr %9, align 8
  %11 = insertvalue { ptr, i32 } poison, ptr %8, 0
  %12 = insertvalue { ptr, i32 } %11, i32 %10, 1
  resume { ptr, i32 } %12

bb4:                                              ; preds = %bb5
  %13 = getelementptr inbounds i8, ptr %_1, i64 32
; invoke core::ptr::drop_in_place::<thread::main::{closure#0}>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCNvCs1ZQ7WksYxcw_6thread4main0EBK_(ptr align 8 %13) #22
          to label %bb3 unwind label %terminate

terminate:                                        ; preds = %bb4
  %14 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable
}

; std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNCNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_000B16_(ptr align 8 %_1) unnamed_addr #1 {
start:
  %_2 = alloca [32 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2, ptr align 8 %_1, i64 32, i1 false)
; call std::thread::spawnhook::ChildSpawnHooks::run
  call void @_ZN3std6thread9spawnhook15ChildSpawnHooks3run17hb3452cd8d94268eeE(ptr align 8 %_2)
  ret void
}

; thread::main::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNCNvCs1ZQ7WksYxcw_6thread4main0B3_(ptr %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_12 = alloca [16 x i8], align 8
  %args = alloca [16 x i8], align 8
  %_10 = alloca [8 x i8], align 8
  %_8 = alloca [16 x i8], align 8
  %tmp = alloca [8 x i8], align 8
  %_2 = alloca [8 x i8], align 8
  store ptr %_1, ptr %tmp, align 8
  store ptr %tmp, ptr %_10, align 8
  store ptr %_10, ptr %_8, align 8
  %1 = getelementptr inbounds i8, ptr %_8, i64 8
  store ptr @vtable.3, ptr %1, align 8
; invoke <core::fmt::rt::Argument>::new_debug::<&dyn core::fmt::Debug>
  invoke void @_RINvMNtNtCslH02haMvknO_4core3fmt2rtNtB3_8Argument9new_debugRDNtB5_5DebugEL_ECs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_12, ptr align 8 %_8)
          to label %bb1 unwind label %cleanup

bb5:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<i32>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArclEECs1ZQ7WksYxcw_6thread(ptr align 8 %tmp) #22
          to label %bb6 unwind label %terminate

cleanup:                                          ; preds = %bb2, %bb1, %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb5

bb1:                                              ; preds = %start
  %6 = getelementptr inbounds nuw %"core::fmt::rt::Argument<'_>", ptr %args, i64 0
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %6, ptr align 8 %_12, i64 16, i1 false)
; invoke <core::fmt::Arguments>::new::<29, 1>
  %7 = invoke { ptr, ptr } @_RINvMs2_NtCslH02haMvknO_4core3fmtNtB6_9Arguments3newKj1d_Kj1_ECs1ZQ7WksYxcw_6thread(ptr align 1 @alloc_4e41000f66def93ffa670c20519e7e48, ptr align 8 %args)
          to label %bb2 unwind label %cleanup

bb2:                                              ; preds = %bb1
  %_5.0 = extractvalue { ptr, ptr } %7, 0
  %_5.1 = extractvalue { ptr, ptr } %7, 1
; invoke std::io::stdio::_eprint
  invoke void @_ZN3std2io5stdio7_eprint17hbab4723ed852db00E(ptr %_5.0, ptr %_5.1)
          to label %bb3 unwind label %cleanup

bb3:                                              ; preds = %bb2
  %8 = load ptr, ptr %tmp, align 8
  store ptr %8, ptr %_2, align 8
; call core::ptr::drop_in_place::<alloc::sync::Arc<i32>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArclEECs1ZQ7WksYxcw_6thread(ptr align 8 %_2)
  ret void

terminate:                                        ; preds = %bb5
  %9 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb6:                                              ; preds = %bb5
  %10 = load ptr, ptr %0, align 8
  %11 = getelementptr inbounds i8, ptr %0, i64 8
  %12 = load i32, ptr %11, align 8
  %13 = insertvalue { ptr, i32 } poison, ptr %10, 0
  %14 = insertvalue { ptr, i32 } %13, i32 %12, 1
  resume { ptr, i32 } %14
}

; <std::io::error::repr_bitpacked::Repr>::data::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal align 8 ptr @_RNCNvMs0_NtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpackedNtB7_4Repr4data0Cs1ZQ7WksYxcw_6thread(ptr %c) unnamed_addr #1 {
start:
  ret ptr %c
}

; <std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNCNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB7_6PacketuENtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0Cs1ZQ7WksYxcw_6thread(ptr align 8 %_1) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_2 = alloca [24 x i8], align 8
  store i64 0, ptr %_2, align 8
  %self = load ptr, ptr %_1, align 8
; invoke core::ptr::drop_in_place::<core::option::Option<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6option6OptionINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEEECs1ZQ7WksYxcw_6thread(ptr align 8 %self)
          to label %bb1 unwind label %cleanup

bb2:                                              ; preds = %cleanup
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %self, ptr align 8 %_2, i64 24, i1 false)
  %1 = load ptr, ptr %0, align 8
  %2 = getelementptr inbounds i8, ptr %0, i64 8
  %3 = load i32, ptr %2, align 8
  %4 = insertvalue { ptr, i32 } poison, ptr %1, 0
  %5 = insertvalue { ptr, i32 } %4, i32 %3, 1
  resume { ptr, i32 } %5

cleanup:                                          ; preds = %start
  %6 = landingpad { ptr, i32 }
          cleanup
  %7 = extractvalue { ptr, i32 } %6, 0
  %8 = extractvalue { ptr, i32 } %6, 1
  store ptr %7, ptr %0, align 8
  %9 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %8, ptr %9, align 8
  br label %bb2

bb1:                                              ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %self, ptr align 8 %_2, i64 24, i1 false)
  ret void
}

; <std::io::error::repr_bitpacked::Repr as core::ops::drop::Drop>::drop::{closure#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal align 8 ptr @_RNCNvXs1_NtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpackedNtB7_4ReprNtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0Cs1ZQ7WksYxcw_6thread(ptr %p) unnamed_addr #1 {
start:
  br label %bb1

bb1:                                              ; preds = %start
; call <core::ptr::non_null::NonNull<_>>::new_unchecked::precondition_check
  call void @_RNvNvMs1_NtNtCslH02haMvknO_4core3ptr8non_nullINtB7_7NonNullpE13new_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %p, ptr align 8 @alloc_f3e0677e290b352e2bbf29c71c865d8b) #26
  br label %bb3

bb3:                                              ; preds = %bb1
  ret ptr %p
}

; <std::rt::lang_start<()>::{closure#0} as core::ops::function::FnOnce<()>>::call_once::{shim:vtable#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal i32 @_RNSNvYNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0INtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_once6vtableCs1ZQ7WksYxcw_6thread(ptr %_1) unnamed_addr #1 {
start:
  %_2 = alloca [0 x i8], align 1
  %0 = load ptr, ptr %_1, align 8
; call <std::rt::lang_start<()>::{closure#0} as core::ops::function::FnOnce<()>>::call_once
  %_0 = call i32 @_RNvYNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0INtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr %0) #25
  ret i32 %_0
}

; <std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1} as core::ops::function::FnOnce<()>>::call_once::{shim:vtable#0}
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNSNvYNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0INtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_once6vtableB17_(ptr %_1) unnamed_addr #1 {
start:
  %_2 = alloca [0 x i8], align 1
; call std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#1}
  call void @_RNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_0B12_(ptr align 8 %_1) #25
  ret void
}

; thread::main
; Function Attrs: nonlazybind uwtable
define hidden void @_RNvCs1ZQ7WksYxcw_6thread4main() unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %e.i = alloca [16 x i8], align 8
  %self.i = alloca [16 x i8], align 8
  %1 = alloca [24 x i8], align 8
  %thread = alloca [24 x i8], align 8
; call <alloc::sync::Arc<i32>>::new
  %x = call ptr @_RNvMse_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclE3newCs1ZQ7WksYxcw_6thread(i32 1) #25
; call std::thread::functions::spawn::<thread::main::{closure#0}, ()>
  call void @_RINvNtNtCs7dz5ZklJ0d7_3std6thread9functions5spawnNCNvCs1ZQ7WksYxcw_6thread4main0uEBP_(ptr sret([24 x i8]) align 8 %thread, ptr %x)
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %1, ptr align 8 %thread, i64 24, i1 false)
; call <std::thread::join_handle::JoinHandle<()>>::join
  %2 = call { ptr, ptr } @_RNvMs0_NtNtCs7dz5ZklJ0d7_3std6thread11join_handleINtB5_10JoinHandleuE4joinCs1ZQ7WksYxcw_6thread(ptr align 8 %1)
  %_5.0 = extractvalue { ptr, ptr } %2, 0
  %_5.1 = extractvalue { ptr, ptr } %2, 1
  store ptr %_5.0, ptr %self.i, align 8
  %3 = getelementptr inbounds i8, ptr %self.i, i64 8
  store ptr %_5.1, ptr %3, align 8
  %4 = load ptr, ptr %self.i, align 8
  %5 = getelementptr inbounds i8, ptr %self.i, i64 8
  %6 = load ptr, ptr %5, align 8
  %7 = ptrtoint ptr %4 to i64
  %8 = icmp eq i64 %7, 0
  %_2.i = select i1 %8, i64 0, i64 1
  %9 = trunc nuw i64 %_2.i to i1
  br i1 %9, label %bb2.i, label %_RNvMNtCslH02haMvknO_4core6resultINtB2_6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EE6unwrapCs1ZQ7WksYxcw_6thread.exit

bb2.i:                                            ; preds = %start
  %10 = load ptr, ptr %self.i, align 8
  %11 = getelementptr inbounds i8, ptr %self.i, i64 8
  %12 = load ptr, ptr %11, align 8
  store ptr %10, ptr %e.i, align 8
  %13 = getelementptr inbounds i8, ptr %e.i, i64 8
  store ptr %12, ptr %13, align 8
; invoke core::result::unwrap_failed
  invoke void @_ZN4core6result13unwrap_failed17h23873bb39ca9a844E(ptr align 1 @alloc_00ae4b301f7fab8ac9617c03fcbd7274, i64 43, ptr align 1 %e.i, ptr align 8 @vtable.5, ptr align 8 @alloc_0a89b346ac3e01952ed8b81f69b4ed5d) #23
          to label %unreachable.i unwind label %cleanup.i

cleanup.i:                                        ; preds = %bb2.i
  %14 = landingpad { ptr, i32 }
          cleanup
  %15 = extractvalue { ptr, i32 } %14, 0
  %16 = extractvalue { ptr, i32 } %14, 1
  store ptr %15, ptr %0, align 8
  %17 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %16, ptr %17, align 8
; invoke core::ptr::drop_in_place::<alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %e.i) #22
          to label %bb5.i unwind label %terminate.i

unreachable.i:                                    ; preds = %bb2.i
  unreachable

terminate.i:                                      ; preds = %cleanup.i
  %18 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb5.i:                                            ; preds = %cleanup.i
  %19 = load ptr, ptr %0, align 8
  %20 = getelementptr inbounds i8, ptr %0, i64 8
  %21 = load i32, ptr %20, align 8
  %22 = insertvalue { ptr, i32 } poison, ptr %19, 0
  %23 = insertvalue { ptr, i32 } %22, i32 %21, 1
  resume { ptr, i32 } %23

_RNvMNtCslH02haMvknO_4core6resultINtB2_6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EE6unwrapCs1ZQ7WksYxcw_6thread.exit: ; preds = %start
  ret void
}

; <alloc::alloc::Global>::alloc_impl
; Function Attrs: inlinehint nonlazybind uwtable
define internal { ptr, i64 } @_RNvMNtCshQKOepsJxml_5alloc5allocNtB2_6Global10alloc_implCs1ZQ7WksYxcw_6thread(ptr align 1 %self, i64 %layout.0, i64 %layout.1, i1 zeroext %zeroed) unnamed_addr #1 {
start:
  %self2 = alloca [8 x i8], align 8
  %self1 = alloca [8 x i8], align 8
  %_10 = alloca [8 x i8], align 8
  %raw_ptr = alloca [8 x i8], align 8
  %_0 = alloca [16 x i8], align 8
  %0 = icmp eq i64 %layout.1, 0
  br i1 %0, label %bb2, label %bb1

bb2:                                              ; preds = %start
  %_17 = inttoptr i64 %layout.0 to ptr
  %data = inttoptr i64 %layout.0 to ptr
  br label %bb7

bb1:                                              ; preds = %start
  br i1 %zeroed, label %bb3, label %bb4

bb7:                                              ; preds = %bb2
  %_21 = inttoptr i64 %layout.0 to ptr
; call <core::ptr::non_null::NonNull<_>>::new_unchecked::precondition_check
  call void @_RNvNvMs1_NtNtCslH02haMvknO_4core3ptr8non_nullINtB7_7NonNullpE13new_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %_21, ptr align 8 @alloc_83e24cd34ddc112099fb30d06ec7ddc6) #26
  br label %bb9

bb9:                                              ; preds = %bb7
  store ptr %data, ptr %_0, align 8
  %1 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 0, ptr %1, align 8
  br label %bb6

bb6:                                              ; preds = %bb14, %bb21, %bb9
  %2 = load ptr, ptr %_0, align 8
  %3 = getelementptr inbounds i8, ptr %_0, i64 8
  %4 = load i64, ptr %3, align 8
  %5 = insertvalue { ptr, i64 } poison, ptr %2, 0
  %6 = insertvalue { ptr, i64 } %5, i64 %4, 1
  ret { ptr, i64 } %6

bb4:                                              ; preds = %bb1
; call __rustc::__rust_no_alloc_shim_is_unstable_v2
  call void @_RNvCshXwFllX56pT_7___rustc35___rust_no_alloc_shim_is_unstable_v2() #29
; call __rustc::__rust_alloc
  %7 = call ptr @_RNvCshXwFllX56pT_7___rustc12___rust_alloc(i64 %layout.1, i64 %layout.0) #29
  store ptr %7, ptr %raw_ptr, align 8
  br label %bb5

bb3:                                              ; preds = %bb1
; call __rustc::__rust_no_alloc_shim_is_unstable_v2
  call void @_RNvCshXwFllX56pT_7___rustc35___rust_no_alloc_shim_is_unstable_v2() #29
; call __rustc::__rust_alloc_zeroed
  %8 = call ptr @_RNvCshXwFllX56pT_7___rustc19___rust_alloc_zeroed(i64 %layout.1, i64 %layout.0) #29
  store ptr %8, ptr %raw_ptr, align 8
  br label %bb5

bb5:                                              ; preds = %bb3, %bb4
  %_36 = load ptr, ptr %raw_ptr, align 8
  %9 = load ptr, ptr %raw_ptr, align 8
  %_37 = ptrtoint ptr %9 to i64
  %_34 = icmp eq i64 %_37, 0
  br i1 %_34, label %bb14, label %bb15

bb15:                                             ; preds = %bb5
  br label %bb16

bb14:                                             ; preds = %bb5
  store ptr null, ptr %self2, align 8
  store ptr null, ptr %self1, align 8
  %10 = load ptr, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %11 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store ptr %10, ptr %_0, align 8
  %12 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %11, ptr %12, align 8
  br label %bb6

bb16:                                             ; preds = %bb15
  %_39 = load ptr, ptr %raw_ptr, align 8
; call <core::ptr::non_null::NonNull<_>>::new_unchecked::precondition_check
  call void @_RNvNvMs1_NtNtCslH02haMvknO_4core3ptr8non_nullINtB7_7NonNullpE13new_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %_39, ptr align 8 @alloc_0d888cb02b73915492fe13f33187a5e6) #26
  br label %bb18

bb18:                                             ; preds = %bb16
  store ptr %_36, ptr %self2, align 8
  %v = load ptr, ptr %self2, align 8
  store ptr %v, ptr %self1, align 8
  %v3 = load ptr, ptr %self1, align 8
  store ptr %v3, ptr %_10, align 8
  %ptr = load ptr, ptr %_10, align 8
  br label %bb19

bb19:                                             ; preds = %bb18
; call <core::ptr::non_null::NonNull<_>>::new_unchecked::precondition_check
  call void @_RNvNvMs1_NtNtCslH02haMvknO_4core3ptr8non_nullINtB7_7NonNullpE13new_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %ptr, ptr align 8 @alloc_83e24cd34ddc112099fb30d06ec7ddc6) #26
  br label %bb21

bb21:                                             ; preds = %bb19
  store ptr %ptr, ptr %_0, align 8
  %13 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %layout.1, ptr %13, align 8
  br label %bb6
}

; <core::result::Result<std::thread::join_handle::JoinHandle<()>, std::io::error::Error>>::expect
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvMNtCslH02haMvknO_4core6resultINtB2_6ResultINtNtNtCs7dz5ZklJ0d7_3std6thread11join_handle10JoinHandleuENtNtNtBO_2io5error5ErrorE6expectCs1ZQ7WksYxcw_6thread(ptr sret([24 x i8]) align 8 %t, ptr align 8 %self, ptr align 1 %msg.0, i64 %msg.1, ptr align 8 %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %1 = alloca [16 x i8], align 8
  %e = alloca [8 x i8], align 8
  %2 = load ptr, ptr %self, align 8
  %3 = ptrtoint ptr %2 to i64
  %4 = icmp eq i64 %3, 0
  %_3 = select i1 %4, i64 1, i64 0
  %5 = trunc nuw i64 %_3 to i1
  br i1 %5, label %bb2, label %bb3

bb2:                                              ; preds = %start
  %6 = getelementptr inbounds i8, ptr %self, i64 8
  %7 = load ptr, ptr %6, align 8
  store ptr %7, ptr %e, align 8
; invoke core::result::unwrap_failed
  invoke void @_ZN4core6result13unwrap_failed17h23873bb39ca9a844E(ptr align 1 %msg.0, i64 %msg.1, ptr align 1 %e, ptr align 8 @vtable.4, ptr align 8 %0) #23
          to label %unreachable unwind label %cleanup

bb3:                                              ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %t, ptr align 8 %self, i64 24, i1 false)
  ret void

bb4:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<std::io::error::Error>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorECs1ZQ7WksYxcw_6thread(ptr align 8 %e) #22
          to label %bb5 unwind label %terminate

cleanup:                                          ; preds = %bb2
  %8 = landingpad { ptr, i32 }
          cleanup
  %9 = extractvalue { ptr, i32 } %8, 0
  %10 = extractvalue { ptr, i32 } %8, 1
  store ptr %9, ptr %1, align 8
  %11 = getelementptr inbounds i8, ptr %1, i64 8
  store i32 %10, ptr %11, align 8
  br label %bb4

unreachable:                                      ; preds = %bb2
  unreachable

terminate:                                        ; preds = %bb4
  %12 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb5:                                              ; preds = %bb4
  %13 = load ptr, ptr %1, align 8
  %14 = getelementptr inbounds i8, ptr %1, i64 8
  %15 = load i32, ptr %14, align 8
  %16 = insertvalue { ptr, i32 } poison, ptr %13, 0
  %17 = insertvalue { ptr, i32 } %16, i32 %15, 1
  resume { ptr, i32 } %17

bb1:                                              ; No predecessors!
  unreachable
}

; <*const ()>::is_aligned_to
; Function Attrs: inlinehint nonlazybind uwtable
define internal zeroext i1 @_RNvMNtNtCslH02haMvknO_4core3ptr9const_ptrPu13is_aligned_toCs1ZQ7WksYxcw_6thread(ptr %self, i64 %align) unnamed_addr #1 {
start:
  %0 = alloca [4 x i8], align 4
  %1 = call i64 @llvm.ctpop.i64(i64 %align)
  %2 = trunc i64 %1 to i32
  store i32 %2, ptr %0, align 4
  %_9 = load i32, ptr %0, align 4
  %_3 = icmp eq i32 %_9, 1
  br i1 %_3, label %bb1, label %bb2

bb2:                                              ; preds = %start
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_fad0cd83b7d1858a846a172eb260e593, ptr inttoptr (i64 85 to ptr), ptr align 8 @alloc_c0d80893222bad7204b632d992bd1b1c) #27
  unreachable

bb1:                                              ; preds = %start
  %_7 = ptrtoint ptr %self to i64
  %_8 = sub i64 %align, 1
  %_6 = and i64 %_7, %_8
  %_0 = icmp eq i64 %_6, 0
  ret i1 %_0
}

; <char>::to_digit
; Function Attrs: inlinehint nonlazybind uwtable
define internal { i32, i32 } @_RNvMNtNtCslH02haMvknO_4core4char7methodsc8to_digitCs1ZQ7WksYxcw_6thread(i32 %self, i32 %radix) unnamed_addr #1 {
start:
  %value = alloca [4 x i8], align 4
  %_0 = alloca [8 x i8], align 4
  %_3 = icmp uge i32 %radix, 2
  br i1 %_3, label %bb1, label %bb3

bb3:                                              ; preds = %bb1, %start
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_78b6a49e36fe808e0ef950c2feb9fafc, ptr inttoptr (i64 143 to ptr), ptr align 8 @alloc_8a77ab6b9cde06750ff27d8fc59b8cee) #27
  unreachable

bb1:                                              ; preds = %start
  %_4 = icmp ule i32 %radix, 36
  br i1 %_4, label %bb2, label %bb3

bb2:                                              ; preds = %bb1
  %_8 = icmp ugt i32 %self, 57
  br i1 %_8, label %bb4, label %bb6

bb6:                                              ; preds = %bb4, %bb2
  %0 = sub i32 %self, 48
  store i32 %0, ptr %value, align 4
  br label %bb7

bb4:                                              ; preds = %bb2
  %_9 = icmp ugt i32 %radix, 10
  br i1 %_9, label %bb5, label %bb6

bb5:                                              ; preds = %bb4
  %_11 = sub i32 %self, 65
  %_10 = and i32 %_11, -33
  %1 = add i32 %_10, 10
  store i32 %1, ptr %value, align 4
  br label %bb7

bb7:                                              ; preds = %bb5, %bb6
  %_15 = load i32, ptr %value, align 4
  %_14 = icmp ult i32 %_15, %radix
  br i1 %_14, label %bb8, label %bb9

bb9:                                              ; preds = %bb7
  %2 = load i32, ptr @anon.bb1184291e2227056541f41645732bac.1, align 4
  %3 = load i32, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.1, i64 4), align 4
  store i32 %2, ptr %_0, align 4
  %4 = getelementptr inbounds i8, ptr %_0, i64 4
  store i32 %3, ptr %4, align 4
  br label %bb10

bb8:                                              ; preds = %bb7
  %5 = load i32, ptr %value, align 4
  %6 = getelementptr inbounds i8, ptr %_0, i64 4
  store i32 %5, ptr %6, align 4
  store i32 1, ptr %_0, align 4
  br label %bb10

bb10:                                             ; preds = %bb8, %bb9
  %7 = load i32, ptr %_0, align 4
  %8 = getelementptr inbounds i8, ptr %_0, i64 4
  %9 = load i32, ptr %8, align 4
  %10 = insertvalue { i32, i32 } poison, i32 %7, 0
  %11 = insertvalue { i32, i32 } %10, i32 %9, 1
  ret { i32, i32 } %11
}

; <std::thread::join_handle::JoinHandle<()>>::join
; Function Attrs: nonlazybind uwtable
define internal { ptr, ptr } @_RNvMs0_NtNtCs7dz5ZklJ0d7_3std6thread11join_handleINtB5_10JoinHandleuE4joinCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 {
start:
  %_2 = alloca [24 x i8], align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2, ptr align 8 %self, i64 24, i1 false)
; call <std::thread::lifecycle::JoinInner<()>>::join
  %0 = call { ptr, ptr } @_RNvMs1_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB5_9JoinInneruE4joinCs1ZQ7WksYxcw_6thread(ptr align 8 %_2)
  %_0.0 = extractvalue { ptr, ptr } %0, 0
  %_0.1 = extractvalue { ptr, ptr } %0, 1
  %1 = insertvalue { ptr, ptr } poison, ptr %_0.0, 0
  %2 = insertvalue { ptr, ptr } %1, ptr %_0.1, 1
  ret { ptr, ptr } %2
}

; <std::thread::lifecycle::JoinInner<()>>::join
; Function Attrs: nonlazybind uwtable
define internal { ptr, ptr } @_RNvMs1_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB5_9JoinInneruE4joinCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_16 = alloca [24 x i8], align 8
  %self2 = alloca [8 x i8], align 8
  %self1 = alloca [24 x i8], align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 16
  %_3 = load i64, ptr %1, align 8
; invoke std::sys::thread::unix::Thread::join
  invoke void @_ZN3std3sys6thread4unix6Thread4join17h374119ce8108eae3E(i64 %_3)
          to label %bb1 unwind label %cleanup

bb7:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<std::thread::thread::Thread>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %self) #22
          to label %bb6 unwind label %terminate

cleanup:                                          ; preds = %bb12, %bb10, %bb1, %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb7

bb1:                                              ; preds = %start
  %_11 = getelementptr inbounds i8, ptr %self, i64 8
; invoke <alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>::is_unique
  %_10 = invoke zeroext i1 @_RNvMsD_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEE9is_uniqueCs1ZQ7WksYxcw_6thread(ptr align 8 %_11)
          to label %bb8 unwind label %cleanup

bb8:                                              ; preds = %bb1
  br i1 %_10, label %bb9, label %bb10

bb10:                                             ; preds = %bb8
  store ptr null, ptr %self2, align 8
; invoke core::option::expect_failed
  invoke void @_ZN4core6option13expect_failed17haa427e232c7e13abE(ptr align 1 @alloc_987f9181f01088182face37be6d0a1cd, i64 41, ptr align 8 @alloc_3a28cdb53e4436609624872b11ce6677) #23
          to label %unreachable unwind label %cleanup

bb9:                                              ; preds = %bb8
  %6 = getelementptr inbounds i8, ptr %self, i64 8
  %_14 = load ptr, ptr %6, align 8
  %_12 = getelementptr inbounds i8, ptr %_14, i64 16
  store ptr %_12, ptr %self2, align 8
  %val = load ptr, ptr %self2, align 8
  store i64 0, ptr %_16, align 8
  %7 = getelementptr inbounds i8, ptr %val, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %self1, ptr align 8 %7, i64 24, i1 false)
  %8 = getelementptr inbounds i8, ptr %val, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %8, ptr align 8 %_16, i64 24, i1 false)
  %_17 = load i64, ptr %self1, align 8
  %9 = trunc nuw i64 %_17 to i1
  br i1 %9, label %bb13, label %bb12

unreachable:                                      ; preds = %bb12, %bb10
  unreachable

bb13:                                             ; preds = %bb9
  %10 = getelementptr inbounds i8, ptr %self1, i64 8
  %val.0 = load ptr, ptr %10, align 8
  %11 = getelementptr inbounds i8, ptr %10, i64 8
  %val.1 = load ptr, ptr %11, align 8
; invoke core::ptr::drop_in_place::<std::thread::thread::Thread>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6thread6ThreadECs1ZQ7WksYxcw_6thread(ptr align 8 %self)
          to label %bb5 unwind label %cleanup3

bb12:                                             ; preds = %bb9
; invoke core::option::unwrap_failed
  invoke void @_ZN4core6option13unwrap_failed17h496213fb77d124e0E(ptr align 8 @alloc_92414da5971243b5d14ea77aefab1338) #23
          to label %unreachable unwind label %cleanup

bb4:                                              ; preds = %cleanup3
  %12 = getelementptr inbounds i8, ptr %self, i64 8
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %12) #22
          to label %bb2 unwind label %terminate

cleanup3:                                         ; preds = %bb13
  %13 = landingpad { ptr, i32 }
          cleanup
  %14 = extractvalue { ptr, i32 } %13, 0
  %15 = extractvalue { ptr, i32 } %13, 1
  store ptr %14, ptr %0, align 8
  %16 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %15, ptr %16, align 8
  br label %bb4

bb5:                                              ; preds = %bb13
  %17 = getelementptr inbounds i8, ptr %self, i64 8
; call core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %17)
  %18 = insertvalue { ptr, ptr } poison, ptr %val.0, 0
  %19 = insertvalue { ptr, ptr } %18, ptr %val.1, 1
  ret { ptr, ptr } %19

terminate:                                        ; preds = %bb6, %bb7, %bb4
  %20 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb2:                                              ; preds = %bb6, %bb4
  %21 = load ptr, ptr %0, align 8
  %22 = getelementptr inbounds i8, ptr %0, i64 8
  %23 = load i32, ptr %22, align 8
  %24 = insertvalue { ptr, i32 } poison, ptr %21, 0
  %25 = insertvalue { ptr, i32 } %24, i32 %23, 1
  resume { ptr, i32 } %25

bb11:                                             ; No predecessors!
  unreachable

bb6:                                              ; preds = %bb7
  %26 = getelementptr inbounds i8, ptr %self, i64 8
; invoke core::ptr::drop_in_place::<alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEEECs1ZQ7WksYxcw_6thread(ptr align 8 %26) #22
          to label %bb2 unwind label %terminate
}

; <core::fmt::Arguments>::as_statically_known_str
; Function Attrs: inlinehint nonlazybind uwtable
define internal { ptr, i64 } @_RNvMs4_NtCslH02haMvknO_4core3fmtNtB5_9Arguments23as_statically_known_strCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [1 x i8], align 1
  %s = alloca [16 x i8], align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 8
  %_6 = load ptr, ptr %1, align 8
  %bits = ptrtoint ptr %_6 to i64
  %_8 = and i64 %bits, 1
  %_7 = icmp eq i64 %_8, 1
  br i1 %_7, label %bb5, label %bb6

bb6:                                              ; preds = %start
  %2 = load ptr, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %3 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store ptr %2, ptr %s, align 8
  %4 = getelementptr inbounds i8, ptr %s, i64 8
  store i64 %3, ptr %4, align 8
  br label %bb7

bb5:                                              ; preds = %start
  %self1 = load ptr, ptr %self, align 8
  %len = lshr i64 %bits, 1
  br label %bb8

bb7:                                              ; preds = %bb10, %bb6
  %5 = load ptr, ptr %s, align 8
  %6 = getelementptr inbounds i8, ptr %s, i64 8
  %7 = load i64, ptr %6, align 8
  %8 = ptrtoint ptr %5 to i64
  %9 = icmp eq i64 %8, 0
  %_18 = select i1 %9, i64 0, i64 1
  %_3 = icmp eq i64 %_18, 1
  %10 = call i1 @llvm.is.constant.i1(i1 %_3)
  %11 = zext i1 %10 to i8
  store i8 %11, ptr %0, align 1
  %12 = load i8, ptr %0, align 1
  %_2 = trunc nuw i8 %12 to i1
  br i1 %_2, label %bb2, label %bb3

bb8:                                              ; preds = %bb5
; call core::slice::raw::from_raw_parts::precondition_check
  call void @_RNvNvNtNtCslH02haMvknO_4core5slice3raw14from_raw_parts18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %self1, i64 1, i64 1, i64 %len, ptr align 8 @alloc_b7187b027e7e7f02d437eb79bad07472) #26
  br label %bb10

bb10:                                             ; preds = %bb8
  store ptr %self1, ptr %s, align 8
  %13 = getelementptr inbounds i8, ptr %s, i64 8
  store i64 %len, ptr %13, align 8
  br label %bb7

bb3:                                              ; preds = %bb7
  %14 = load ptr, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %15 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store ptr %14, ptr %s, align 8
  %16 = getelementptr inbounds i8, ptr %s, i64 8
  store i64 %15, ptr %16, align 8
  br label %bb4

bb2:                                              ; preds = %bb7
  br label %bb4

bb4:                                              ; preds = %bb2, %bb3
  %17 = load ptr, ptr %s, align 8
  %18 = getelementptr inbounds i8, ptr %s, i64 8
  %19 = load i64, ptr %18, align 8
  %20 = insertvalue { ptr, i64 } poison, ptr %17, 0
  %21 = insertvalue { ptr, i64 } %20, i64 %19, 1
  ret { ptr, i64 } %21
}

; <alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>::is_unique
; Function Attrs: inlinehint nonlazybind uwtable
define internal zeroext i1 @_RNvMsD_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEE9is_uniqueCs1ZQ7WksYxcw_6thread(ptr align 8 %this) unnamed_addr #1 {
start:
  %unique = alloca [1 x i8], align 1
  %_10 = load ptr, ptr %this, align 8
  %_13 = getelementptr inbounds i8, ptr %_10, i64 8
; call core::sync::atomic::atomic_compare_exchange::<usize>
  %0 = call { i64, i64 } @_RINvNtNtCslH02haMvknO_4core4sync6atomic23atomic_compare_exchangejECs1ZQ7WksYxcw_6thread(ptr %_13, i64 1, i64 -1, i8 2, i8 0) #25
  %_4.0 = extractvalue { i64, i64 } %0, 0
  %_4.1 = extractvalue { i64, i64 } %0, 1
  %_2 = icmp eq i64 %_4.0, 0
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
  store i8 0, ptr %unique, align 1
  br label %bb3

bb1:                                              ; preds = %start
  %_16 = load ptr, ptr %this, align 8
; call core::sync::atomic::atomic_load::<usize>
  %_6 = call i64 @_RINvNtNtCslH02haMvknO_4core4sync6atomic11atomic_loadjECs1ZQ7WksYxcw_6thread(ptr %_16, i8 2) #25
  %1 = icmp eq i64 %_6, 1
  %2 = zext i1 %1 to i8
  store i8 %2, ptr %unique, align 1
  %_21 = load ptr, ptr %this, align 8
  %_25 = getelementptr inbounds i8, ptr %_21, i64 8
; call core::sync::atomic::atomic_store::<usize>
  call void @_RINvNtNtCslH02haMvknO_4core4sync6atomic12atomic_storejECs1ZQ7WksYxcw_6thread(ptr %_25, i64 1, i8 1) #25
  br label %bb3

bb3:                                              ; preds = %bb1, %bb2
  %3 = load i8, ptr %unique, align 1
  %4 = trunc nuw i8 %3 to i1
  ret i1 %4
}

; <alloc::sync::Arc<i32>>::new
; Function Attrs: inlinehint nonlazybind uwtable
define internal ptr @_RNvMse_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclE3newCs1ZQ7WksYxcw_6thread(i32 %data) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_4 = alloca [8 x i8], align 8
  %_3 = alloca [24 x i8], align 8
  store i64 1, ptr %_4, align 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_3, ptr align 8 %_4, i64 8, i1 false)
  %1 = getelementptr inbounds i8, ptr %_3, i64 8
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %1, ptr align 8 %_4, i64 8, i1 false)
  %2 = getelementptr inbounds i8, ptr %_3, i64 16
  store i32 %data, ptr %2, align 8
; invoke alloc::alloc::exchange_malloc
  %_2.i = invoke ptr @_RNvNtCshQKOepsJxml_5alloc5alloc15exchange_mallocCs1ZQ7WksYxcw_6thread(i64 24, i64 8)
          to label %_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxINtNtB4_4sync8ArcInnerlEE3newCs1ZQ7WksYxcw_6thread.exit unwind label %cleanup.i

cleanup.i:                                        ; preds = %start
  %3 = landingpad { ptr, i32 }
          cleanup
  %4 = extractvalue { ptr, i32 } %3, 0
  %5 = extractvalue { ptr, i32 } %3, 1
  store ptr %4, ptr %0, align 8
  %6 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %5, ptr %6, align 8
  %7 = load ptr, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  %9 = load i32, ptr %8, align 8
  %10 = insertvalue { ptr, i32 } poison, ptr %7, 0
  %11 = insertvalue { ptr, i32 } %10, i32 %9, 1
  resume { ptr, i32 } %11

_RNvMNtCshQKOepsJxml_5alloc5boxedINtB2_3BoxINtNtB4_4sync8ArcInnerlEE3newCs1ZQ7WksYxcw_6thread.exit: ; preds = %start
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_2.i, ptr align 8 %_3, i64 24, i1 false)
  ret ptr %_2.i
}

; <alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>::drop_slow
; Function Attrs: noinline nonlazybind uwtable
define internal void @_RNvMsn_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEE9drop_slowCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #3 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_weak = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
  %_4 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %_3, ptr %_weak, align 8
  %1 = getelementptr inbounds i8, ptr %_weak, i64 8
  store ptr %_4, ptr %1, align 8
  %self1 = load ptr, ptr %self, align 8
  %_6 = getelementptr inbounds i8, ptr %self1, i64 16
; invoke core::ptr::drop_in_place::<std::thread::lifecycle::Packet<()>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEECs1ZQ7WksYxcw_6thread(ptr align 8 %_6)
          to label %bb1 unwind label %cleanup

bb3:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<alloc::sync::Weak<std::thread::lifecycle::Packet<()>, &alloc::alloc::Global>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeakINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuERNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_weak) #22
          to label %bb4 unwind label %terminate

cleanup:                                          ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb3

bb1:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::sync::Weak<std::thread::lifecycle::Packet<()>, &alloc::alloc::Global>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeakINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuERNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_weak)
  ret void

terminate:                                        ; preds = %bb3
  %6 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb4:                                              ; preds = %bb3
  %7 = load ptr, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  %9 = load i32, ptr %8, align 8
  %10 = insertvalue { ptr, i32 } poison, ptr %7, 0
  %11 = insertvalue { ptr, i32 } %10, i32 %9, 1
  resume { ptr, i32 } %11
}

; <alloc::sync::Arc<std::thread::scoped::ScopeData>>::drop_slow
; Function Attrs: noinline nonlazybind uwtable
define internal void @_RNvMsn_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataE9drop_slowCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #3 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_weak = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
  %_4 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %_3, ptr %_weak, align 8
  %1 = getelementptr inbounds i8, ptr %_weak, i64 8
  store ptr %_4, ptr %1, align 8
  %self1 = load ptr, ptr %self, align 8
  %_6 = getelementptr inbounds i8, ptr %self1, i64 16
; invoke core::ptr::drop_in_place::<std::thread::scoped::ScopeData>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataECs1ZQ7WksYxcw_6thread(ptr align 8 %_6)
          to label %bb1 unwind label %cleanup

bb3:                                              ; preds = %cleanup
; invoke core::ptr::drop_in_place::<alloc::sync::Weak<std::thread::scoped::ScopeData, &alloc::alloc::Global>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeakNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataRNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_weak) #22
          to label %bb4 unwind label %terminate

cleanup:                                          ; preds = %start
  %2 = landingpad { ptr, i32 }
          cleanup
  %3 = extractvalue { ptr, i32 } %2, 0
  %4 = extractvalue { ptr, i32 } %2, 1
  store ptr %3, ptr %0, align 8
  %5 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %4, ptr %5, align 8
  br label %bb3

bb1:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::sync::Weak<std::thread::scoped::ScopeData, &alloc::alloc::Global>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeakNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataRNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_weak)
  ret void

terminate:                                        ; preds = %bb3
  %6 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb4:                                              ; preds = %bb3
  %7 = load ptr, ptr %0, align 8
  %8 = getelementptr inbounds i8, ptr %0, i64 8
  %9 = load i32, ptr %8, align 8
  %10 = insertvalue { ptr, i32 } poison, ptr %7, 0
  %11 = insertvalue { ptr, i32 } %10, i32 %9, 1
  resume { ptr, i32 } %11
}

; <alloc::sync::Arc<i32>>::drop_slow
; Function Attrs: noinline nonlazybind uwtable
define internal void @_RNvMsn_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclE9drop_slowCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #3 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_weak = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
  %_4 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %_3, ptr %_weak, align 8
  %1 = getelementptr inbounds i8, ptr %_weak, i64 8
  store ptr %_4, ptr %1, align 8
  %self1 = load ptr, ptr %self, align 8
  %_6 = getelementptr inbounds i8, ptr %self1, i64 16
  br label %bb1

bb1:                                              ; preds = %start
; call core::ptr::drop_in_place::<alloc::sync::Weak<i32, &alloc::alloc::Global>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeaklRNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_weak)
  ret void

bb3:                                              ; No predecessors!
; invoke core::ptr::drop_in_place::<alloc::sync::Weak<i32, &alloc::alloc::Global>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtCshQKOepsJxml_5alloc4sync4WeaklRNtNtBL_5alloc6GlobalEECs1ZQ7WksYxcw_6thread(ptr align 8 %_weak) #22
          to label %bb4 unwind label %terminate

terminate:                                        ; preds = %bb3
  %2 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb4:                                              ; preds = %bb3
  %3 = load ptr, ptr %0, align 8
  %4 = getelementptr inbounds i8, ptr %0, i64 8
  %5 = load i32, ptr %4, align 8
  %6 = insertvalue { ptr, i32 } poison, ptr %3, 0
  %7 = insertvalue { ptr, i32 } %6, i32 %5, 1
  resume { ptr, i32 } %7
}

; <usize>::from_ascii_radix
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvMsv_NtCslH02haMvknO_4core3numj16from_ascii_radixCs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_0, ptr align 1 %0, i64 %1, i32 %radix) unnamed_addr #1 {
start:
  %is_positive = alloca [1 x i8], align 1
  %result = alloca [8 x i8], align 8
  %_44 = alloca [16 x i8], align 8
  %_38 = alloca [8 x i8], align 4
  %mul = alloca [16 x i8], align 8
  %_20 = alloca [8 x i8], align 4
  %src = alloca [16 x i8], align 8
  store ptr %0, ptr %src, align 8
  %2 = getelementptr inbounds i8, ptr %src, i64 8
  store i64 %1, ptr %2, align 8
  %_3 = icmp ugt i32 2, %radix
  br i1 %_3, label %bb2, label %bb1

bb1:                                              ; preds = %start
  %_4 = icmp ugt i32 %radix, 36
  br i1 %_4, label %bb2, label %bb3

bb2:                                              ; preds = %bb1, %start
; call core::num::from_ascii_radix_panic
  call void @_ZN4core3num22from_ascii_radix_panic17hf758b1b01e3e1163E(i32 %radix, ptr align 8 @alloc_e47147e3e821e7b67e6e282bce2e2cf5) #27
  unreachable

bb3:                                              ; preds = %bb1
  %3 = load ptr, ptr %src, align 8
  %4 = getelementptr inbounds i8, ptr %src, i64 8
  %_58 = load i64, ptr %4, align 8
  %_6 = icmp eq i64 %_58, 0
  br i1 %_6, label %bb4, label %bb5

bb5:                                              ; preds = %bb3
  %_7 = icmp eq i64 %_58, 1
  br i1 %_7, label %bb7, label %bb6

bb4:                                              ; preds = %bb3
  %5 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 0, ptr %5, align 1
  store i8 1, ptr %_0, align 8
  br label %bb34

bb6:                                              ; preds = %bb7, %bb5
  %_8 = icmp uge i64 %_58, 1
  br i1 %_8, label %bb9, label %bb8

bb7:                                              ; preds = %bb5
  %6 = load ptr, ptr %src, align 8
  %7 = getelementptr inbounds i8, ptr %src, i64 8
  %8 = load i64, ptr %7, align 8
  %9 = getelementptr inbounds nuw i8, ptr %6, i64 0
  %10 = load i8, ptr %9, align 1
  switch i8 %10, label %bb6 [
    i8 43, label %bb12
    i8 45, label %bb12
  ]

bb12:                                             ; preds = %bb7, %bb7
  %11 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 1, ptr %11, align 1
  store i8 1, ptr %_0, align 8
  br label %bb34

bb34:                                             ; preds = %bb4, %bb33, %bb31, %bb12
  ret void

bb8:                                              ; preds = %bb10, %bb9, %bb6
  store i8 1, ptr %is_positive, align 1
  br label %bb13

bb9:                                              ; preds = %bb6
  %12 = load ptr, ptr %src, align 8
  %13 = getelementptr inbounds i8, ptr %src, i64 8
  %14 = load i64, ptr %13, align 8
  %15 = getelementptr inbounds nuw i8, ptr %12, i64 0
  %16 = load i8, ptr %15, align 1
  switch i8 %16, label %bb8 [
    i8 43, label %bb11
    i8 45, label %bb10
  ]

bb11:                                             ; preds = %bb9
  %17 = load ptr, ptr %src, align 8
  %18 = getelementptr inbounds i8, ptr %src, i64 8
  %19 = load i64, ptr %18, align 8
  %rest.0 = getelementptr inbounds nuw i8, ptr %17, i64 1
  %rest.1 = sub i64 %19, 1
  store i8 1, ptr %is_positive, align 1
  store ptr %rest.0, ptr %src, align 8
  %20 = getelementptr inbounds i8, ptr %src, i64 8
  store i64 %rest.1, ptr %20, align 8
  br label %bb13

bb10:                                             ; preds = %bb9
  br label %bb8

bb13:                                             ; preds = %bb8, %bb11
  store i64 0, ptr %result, align 8
  %digits.0 = load ptr, ptr %src, align 8
  %21 = getelementptr inbounds i8, ptr %src, i64 8
  %digits.1 = load i64, ptr %21, align 8
  %_59 = icmp ule i32 %radix, 16
  br i1 %_59, label %bb35, label %bb36

bb36:                                             ; preds = %bb13
  br label %bb21

bb35:                                             ; preds = %bb13
  %_12 = icmp ule i64 %digits.1, 16
  br i1 %_12, label %bb14, label %bb21

bb21:                                             ; preds = %bb35, %bb36
  br label %bb22

bb14:                                             ; preds = %bb35
  br label %bb15

bb22:                                             ; preds = %bb30, %bb21
  %22 = load ptr, ptr %src, align 8
  %23 = getelementptr inbounds i8, ptr %src, i64 8
  %_31 = load i64, ptr %23, align 8
  %_32 = icmp uge i64 %_31, 1
  br i1 %_32, label %bb23, label %bb31

bb31:                                             ; preds = %bb15, %bb22
  %24 = load i64, ptr %result, align 8
  %25 = getelementptr inbounds i8, ptr %_0, i64 8
  store i64 %24, ptr %25, align 8
  store i8 0, ptr %_0, align 8
  br label %bb34

bb23:                                             ; preds = %bb22
  %26 = load ptr, ptr %src, align 8
  %27 = getelementptr inbounds i8, ptr %src, i64 8
  %28 = load i64, ptr %27, align 8
  %c = getelementptr inbounds nuw i8, ptr %26, i64 0
  %29 = load ptr, ptr %src, align 8
  %30 = getelementptr inbounds i8, ptr %src, i64 8
  %31 = load i64, ptr %30, align 8
  %rest.01 = getelementptr inbounds nuw i8, ptr %29, i64 1
  %rest.12 = sub i64 %31, 1
  %rhs = zext i32 %radix to i64
  %_64 = load i64, ptr %result, align 8
  %32 = call { i64, i1 } @llvm.umul.with.overflow.i64(i64 %_64, i64 %rhs)
  %_63.0 = extractvalue { i64, i1 } %32, 0
  %_63.1 = extractvalue { i64, i1 } %32, 1
  br i1 %_63.1, label %bb38, label %bb40

bb40:                                             ; preds = %bb23
  %33 = getelementptr inbounds i8, ptr %mul, i64 8
  store i64 %_63.0, ptr %33, align 8
  store i64 1, ptr %mul, align 8
  br label %bb37

bb38:                                             ; preds = %bb23
  %34 = load i64, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %35 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store i64 %34, ptr %mul, align 8
  %36 = getelementptr inbounds i8, ptr %mul, i64 8
  store i64 %35, ptr %36, align 8
  br label %bb37

bb37:                                             ; preds = %bb38, %bb40
  %_40 = load i8, ptr %c, align 1
  %_39 = zext i8 %_40 to i32
; call <char>::to_digit
  %37 = call { i32, i32 } @_RNvMNtNtCslH02haMvknO_4core4char7methodsc8to_digitCs1ZQ7WksYxcw_6thread(i32 %_39, i32 %radix) #25
  %38 = extractvalue { i32, i32 } %37, 0
  %39 = extractvalue { i32, i32 } %37, 1
  store i32 %38, ptr %_38, align 4
  %40 = getelementptr inbounds i8, ptr %_38, i64 4
  store i32 %39, ptr %40, align 4
  %41 = load i32, ptr %_38, align 4
  %42 = getelementptr inbounds i8, ptr %_38, i64 4
  %43 = load i32, ptr %42, align 4
  %_41 = zext i32 %41 to i64
  %44 = trunc nuw i64 %_41 to i1
  br i1 %44, label %bb26, label %bb25

bb26:                                             ; preds = %bb37
  %45 = getelementptr inbounds i8, ptr %_38, i64 4
  %value = load i32, ptr %45, align 4
  %x = zext i32 %value to i64
  %_43 = load i64, ptr %mul, align 8
  %46 = getelementptr inbounds i8, ptr %mul, i64 8
  %47 = load i64, ptr %46, align 8
  %48 = trunc nuw i64 %_43 to i1
  br i1 %48, label %bb28, label %bb27

bb25:                                             ; preds = %bb37
  %49 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 1, ptr %49, align 1
  store i8 1, ptr %_0, align 8
  br label %bb32

bb32:                                             ; preds = %bb29, %bb27, %bb25
  br label %bb33

bb28:                                             ; preds = %bb26
  %50 = getelementptr inbounds i8, ptr %mul, i64 8
  %51 = load i64, ptr %50, align 8
  store i64 %51, ptr %result, align 8
  %52 = load i64, ptr %result, align 8
  %_69.0 = add i64 %52, %x
  %_69.1 = icmp ult i64 %_69.0, %52
  br i1 %_69.1, label %bb42, label %bb44

bb27:                                             ; preds = %bb26
  %53 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 2, ptr %53, align 1
  store i8 1, ptr %_0, align 8
  br label %bb32

bb44:                                             ; preds = %bb28
  %54 = load i64, ptr %result, align 8
  %_70 = add nuw i64 %54, %x
  %55 = getelementptr inbounds i8, ptr %_44, i64 8
  store i64 %_70, ptr %55, align 8
  store i64 1, ptr %_44, align 8
  br label %bb41

bb42:                                             ; preds = %bb28
  %56 = load i64, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %57 = load i64, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store i64 %56, ptr %_44, align 8
  %58 = getelementptr inbounds i8, ptr %_44, i64 8
  store i64 %57, ptr %58, align 8
  br label %bb41

bb41:                                             ; preds = %bb42, %bb44
  %_45 = load i64, ptr %_44, align 8
  %59 = getelementptr inbounds i8, ptr %_44, i64 8
  %60 = load i64, ptr %59, align 8
  %61 = trunc nuw i64 %_45 to i1
  br i1 %61, label %bb30, label %bb29

bb30:                                             ; preds = %bb41
  %62 = getelementptr inbounds i8, ptr %_44, i64 8
  %63 = load i64, ptr %62, align 8
  store i64 %63, ptr %result, align 8
  store ptr %rest.01, ptr %src, align 8
  %64 = getelementptr inbounds i8, ptr %src, i64 8
  store i64 %rest.12, ptr %64, align 8
  br label %bb22

bb29:                                             ; preds = %bb41
  %65 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 2, ptr %65, align 1
  store i8 1, ptr %_0, align 8
  br label %bb32

bb33:                                             ; preds = %bb19, %bb32
  br label %bb34

bb15:                                             ; preds = %bb20, %bb14
  %66 = load ptr, ptr %src, align 8
  %67 = getelementptr inbounds i8, ptr %src, i64 8
  %_14 = load i64, ptr %67, align 8
  %_15 = icmp uge i64 %_14, 1
  br i1 %_15, label %bb16, label %bb31

bb16:                                             ; preds = %bb15
  %68 = load ptr, ptr %src, align 8
  %69 = getelementptr inbounds i8, ptr %src, i64 8
  %70 = load i64, ptr %69, align 8
  %c3 = getelementptr inbounds nuw i8, ptr %68, i64 0
  %71 = load ptr, ptr %src, align 8
  %72 = getelementptr inbounds i8, ptr %src, i64 8
  %73 = load i64, ptr %72, align 8
  %rest.04 = getelementptr inbounds nuw i8, ptr %71, i64 1
  %rest.15 = sub i64 %73, 1
  %_18 = load i64, ptr %result, align 8
  %_19 = zext i32 %radix to i64
  %74 = mul i64 %_18, %_19
  store i64 %74, ptr %result, align 8
  %_22 = load i8, ptr %c3, align 1
  %_21 = zext i8 %_22 to i32
; call <char>::to_digit
  %75 = call { i32, i32 } @_RNvMNtNtCslH02haMvknO_4core4char7methodsc8to_digitCs1ZQ7WksYxcw_6thread(i32 %_21, i32 %radix) #25
  %76 = extractvalue { i32, i32 } %75, 0
  %77 = extractvalue { i32, i32 } %75, 1
  store i32 %76, ptr %_20, align 4
  %78 = getelementptr inbounds i8, ptr %_20, i64 4
  store i32 %77, ptr %78, align 4
  %79 = load i32, ptr %_20, align 4
  %80 = getelementptr inbounds i8, ptr %_20, i64 4
  %81 = load i32, ptr %80, align 4
  %_23 = zext i32 %79 to i64
  %82 = trunc nuw i64 %_23 to i1
  br i1 %82, label %bb20, label %bb19

bb20:                                             ; preds = %bb16
  %83 = getelementptr inbounds i8, ptr %_20, i64 4
  %x6 = load i32, ptr %83, align 4
  %_25 = load i64, ptr %result, align 8
  %_26 = zext i32 %x6 to i64
  %84 = add i64 %_25, %_26
  store i64 %84, ptr %result, align 8
  store ptr %rest.04, ptr %src, align 8
  %85 = getelementptr inbounds i8, ptr %src, i64 8
  store i64 %rest.15, ptr %85, align 8
  br label %bb15

bb19:                                             ; preds = %bb16
  %86 = getelementptr inbounds i8, ptr %_0, i64 1
  store i8 1, ptr %86, align 1
  store i8 1, ptr %_0, align 8
  br label %bb33

bb18:                                             ; No predecessors!
  unreachable
}

; alloc::alloc::exchange_malloc
; Function Attrs: inlinehint nonlazybind uwtable
define internal ptr @_RNvNtCshQKOepsJxml_5alloc5alloc15exchange_mallocCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align) unnamed_addr #1 {
start:
  %_4 = alloca [16 x i8], align 8
  br label %bb4

bb4:                                              ; preds = %start
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_3bbdea8d157d20efad4ca5c7a5233d29) #26
  br label %bb5

bb5:                                              ; preds = %bb4
; call <alloc::alloc::Global>::alloc_impl
  %0 = call { ptr, i64 } @_RNvMNtCshQKOepsJxml_5alloc5allocNtB2_6Global10alloc_implCs1ZQ7WksYxcw_6thread(ptr align 1 inttoptr (i64 1 to ptr), i64 %align, i64 %size, i1 zeroext false) #25
  %1 = extractvalue { ptr, i64 } %0, 0
  %2 = extractvalue { ptr, i64 } %0, 1
  store ptr %1, ptr %_4, align 8
  %3 = getelementptr inbounds i8, ptr %_4, i64 8
  store i64 %2, ptr %3, align 8
  %4 = load ptr, ptr %_4, align 8
  %5 = getelementptr inbounds i8, ptr %_4, i64 8
  %6 = load i64, ptr %5, align 8
  %7 = ptrtoint ptr %4 to i64
  %8 = icmp eq i64 %7, 0
  %_5 = select i1 %8, i64 1, i64 0
  %9 = trunc nuw i64 %_5 to i1
  br i1 %9, label %bb2, label %bb3

bb2:                                              ; preds = %bb5
; call alloc::alloc::handle_alloc_error
  call void @_ZN5alloc5alloc18handle_alloc_error17h841640659ea7a4e7E(i64 %align, i64 %size) #23
  unreachable

bb3:                                              ; preds = %bb5
  %ptr.0 = load ptr, ptr %_4, align 8
  %10 = getelementptr inbounds i8, ptr %_4, i64 8
  %ptr.1 = load i64, ptr %10, align 8
  ret ptr %ptr.0

bb1:                                              ; No predecessors!
  unreachable
}

; core::intrinsics::cold_path
; Function Attrs: cold nounwind nonlazybind uwtable
define internal void @_RNvNtCslH02haMvknO_4core10intrinsics9cold_pathCs1ZQ7WksYxcw_6thread() unnamed_addr #5 {
start:
  ret void
}

; core::char::methods::encode_utf8_raw
; Function Attrs: inlinehint nonlazybind uwtable
define internal { ptr, i64 } @_RNvNtNtCslH02haMvknO_4core4char7methods15encode_utf8_rawCs1ZQ7WksYxcw_6thread(i32 %code, ptr align 1 %dst.0, i64 %dst.1) unnamed_addr #1 {
start:
  %len = alloca [8 x i8], align 8
  %_11 = icmp ult i32 %code, 128
  br i1 %_11, label %bb10, label %bb5

bb5:                                              ; preds = %start
  %_12 = icmp ult i32 %code, 2048
  br i1 %_12, label %bb9, label %bb6

bb10:                                             ; preds = %start
  store i64 1, ptr %len, align 8
  br label %bb4

bb6:                                              ; preds = %bb5
  %_13 = icmp ult i32 %code, 65536
  br i1 %_13, label %bb8, label %bb7

bb9:                                              ; preds = %bb5
  store i64 2, ptr %len, align 8
  br label %bb4

bb7:                                              ; preds = %bb6
  store i64 4, ptr %len, align 8
  br label %bb4

bb8:                                              ; preds = %bb6
  store i64 3, ptr %len, align 8
  br label %bb4

bb4:                                              ; preds = %bb10, %bb9, %bb8, %bb7
  %_6 = load i64, ptr %len, align 8
  %_4 = icmp ult i64 %dst.1, %_6
  br i1 %_4, label %bb1, label %bb2

bb2:                                              ; preds = %bb4
; call core::char::methods::encode_utf8_raw_unchecked
  call void @_RNvNtNtCslH02haMvknO_4core4char7methods25encode_utf8_raw_uncheckedCs1ZQ7WksYxcw_6thread(i32 %code, ptr %dst.0) #25
  br label %bb11

bb1:                                              ; preds = %bb4
  %0 = load i64, ptr %len, align 8
; call core::char::methods::encode_utf8_raw::do_panic::runtime
  call void @_ZN4core4char7methods15encode_utf8_raw8do_panic7runtime17h4a4a3f74cecdac32E(i32 %code, i64 %0, i64 %dst.1, ptr align 8 @alloc_b528e8a3045478103eaf8061bf72a7d4) #23
  unreachable

bb11:                                             ; preds = %bb2
  %1 = load i64, ptr %len, align 8
; call core::slice::raw::from_raw_parts_mut::precondition_check
  call void @_RNvNvNtNtCslH02haMvknO_4core5slice3raw18from_raw_parts_mut18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %dst.0, i64 1, i64 1, i64 %1, ptr align 8 @alloc_76f0f77d4c038b1fb723da74e918f58f) #26
  br label %bb13

bb13:                                             ; preds = %bb11
  %_18.1 = load i64, ptr %len, align 8
  %2 = insertvalue { ptr, i64 } poison, ptr %dst.0, 0
  %3 = insertvalue { ptr, i64 } %2, i64 %_18.1, 1
  ret { ptr, i64 } %3
}

; core::char::methods::encode_utf8_raw_unchecked
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvNtNtCslH02haMvknO_4core4char7methods25encode_utf8_raw_uncheckedCs1ZQ7WksYxcw_6thread(i32 %code, ptr %dst) unnamed_addr #1 {
start:
  %len = alloca [8 x i8], align 8
  %_28 = icmp ult i32 %code, 128
  br i1 %_28, label %bb12, label %bb7

bb7:                                              ; preds = %start
  %_29 = icmp ult i32 %code, 2048
  br i1 %_29, label %bb11, label %bb8

bb12:                                             ; preds = %start
  store i64 1, ptr %len, align 8
  %0 = trunc i32 %code to i8
  store i8 %0, ptr %dst, align 1
  br label %bb5

bb8:                                              ; preds = %bb7
  %_30 = icmp ult i32 %code, 65536
  br i1 %_30, label %bb10, label %bb9

bb11:                                             ; preds = %bb7
  store i64 2, ptr %len, align 8
  br label %bb13

bb9:                                              ; preds = %bb8
  store i64 4, ptr %len, align 8
  br label %bb13

bb10:                                             ; preds = %bb8
  store i64 3, ptr %len, align 8
  br label %bb13

bb13:                                             ; preds = %bb11, %bb10, %bb9
  %_6 = and i32 %code, 63
  %_5 = trunc i32 %_6 to i8
  %last1 = or i8 %_5, -128
  %_10 = lshr i32 %code, 6
  %_9 = and i32 %_10, 63
  %_8 = trunc i32 %_9 to i8
  %last2 = or i8 %_8, -128
  %_14 = lshr i32 %code, 12
  %_13 = and i32 %_14, 63
  %_12 = trunc i32 %_13 to i8
  %last3 = or i8 %_12, -128
  %_18 = lshr i32 %code, 18
  %_17 = and i32 %_18, 63
  %_16 = trunc i32 %_17 to i8
  %last4 = or i8 %_16, -16
  %_20 = load i64, ptr %len, align 8
  %_19 = icmp eq i64 %_20, 2
  br i1 %_19, label %bb1, label %bb2

bb2:                                              ; preds = %bb13
  %1 = load i64, ptr %len, align 8
  %_22 = icmp eq i64 %1, 3
  br i1 %_22, label %bb3, label %bb4

bb1:                                              ; preds = %bb13
  %2 = or i8 %last2, -64
  store i8 %2, ptr %dst, align 1
  %_21 = getelementptr inbounds nuw i8, ptr %dst, i64 1
  store i8 %last1, ptr %_21, align 1
  br label %bb5

bb4:                                              ; preds = %bb2
  store i8 %last4, ptr %dst, align 1
  %_25 = getelementptr inbounds nuw i8, ptr %dst, i64 1
  store i8 %last3, ptr %_25, align 1
  %_26 = getelementptr inbounds nuw i8, ptr %dst, i64 2
  store i8 %last2, ptr %_26, align 1
  %_27 = getelementptr inbounds nuw i8, ptr %dst, i64 3
  store i8 %last1, ptr %_27, align 1
  br label %bb6

bb3:                                              ; preds = %bb2
  %3 = or i8 %last3, -32
  store i8 %3, ptr %dst, align 1
  %_23 = getelementptr inbounds nuw i8, ptr %dst, i64 1
  store i8 %last2, ptr %_23, align 1
  %_24 = getelementptr inbounds nuw i8, ptr %dst, i64 2
  store i8 %last1, ptr %_24, align 1
  br label %bb5

bb6:                                              ; preds = %bb5, %bb4
  ret void

bb5:                                              ; preds = %bb12, %bb1, %bb3
  br label %bb6
}

; core::sync::atomic::fence
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 %order) unnamed_addr #1 {
start:
  %_2 = zext i8 %order to i64
  switch i64 %_2, label %bb1 [
    i64 0, label %bb2
    i64 1, label %bb5
    i64 2, label %bb6
    i64 3, label %bb4
    i64 4, label %bb3
  ]

bb1:                                              ; preds = %start
  unreachable

bb2:                                              ; preds = %start
; call core::panicking::panic_fmt
  call void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr @alloc_929e9b2e7b7429614ca4fc017efff666, ptr inttoptr (i64 83 to ptr), ptr align 8 @alloc_db6ba8540f6d66fba070518cf8424124) #27
  unreachable

bb5:                                              ; preds = %start
  fence release
  br label %bb7

bb6:                                              ; preds = %start
  fence acquire
  br label %bb7

bb4:                                              ; preds = %start
  fence acq_rel
  br label %bb7

bb3:                                              ; preds = %start
  fence seq_cst
  br label %bb7

bb7:                                              ; preds = %bb3, %bb4, %bb6, %bb5
  ret void
}

; std::io::error::repr_bitpacked::kind_from_prim
; Function Attrs: inlinehint nonlazybind uwtable
define internal i8 @_RNvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked14kind_from_primCs1ZQ7WksYxcw_6thread(i32 %ek) unnamed_addr #1 {
start:
  %_0 = alloca [1 x i8], align 1
  %_3 = icmp eq i32 %ek, 0
  br i1 %_3, label %bb1, label %bb2

bb2:                                              ; preds = %start
  %_5 = icmp eq i32 %ek, 1
  br i1 %_5, label %bb3, label %bb4

bb1:                                              ; preds = %start
  store i8 0, ptr %_0, align 1
  br label %bb85

bb4:                                              ; preds = %bb2
  %_7 = icmp eq i32 %ek, 2
  br i1 %_7, label %bb5, label %bb6

bb3:                                              ; preds = %bb2
  store i8 1, ptr %_0, align 1
  br label %bb85

bb6:                                              ; preds = %bb4
  %_9 = icmp eq i32 %ek, 3
  br i1 %_9, label %bb7, label %bb8

bb5:                                              ; preds = %bb4
  store i8 2, ptr %_0, align 1
  br label %bb85

bb8:                                              ; preds = %bb6
  %_11 = icmp eq i32 %ek, 4
  br i1 %_11, label %bb9, label %bb10

bb7:                                              ; preds = %bb6
  store i8 3, ptr %_0, align 1
  br label %bb85

bb10:                                             ; preds = %bb8
  %_13 = icmp eq i32 %ek, 5
  br i1 %_13, label %bb11, label %bb12

bb9:                                              ; preds = %bb8
  store i8 4, ptr %_0, align 1
  br label %bb85

bb12:                                             ; preds = %bb10
  %_15 = icmp eq i32 %ek, 6
  br i1 %_15, label %bb13, label %bb14

bb11:                                             ; preds = %bb10
  store i8 5, ptr %_0, align 1
  br label %bb85

bb14:                                             ; preds = %bb12
  %_17 = icmp eq i32 %ek, 7
  br i1 %_17, label %bb15, label %bb16

bb13:                                             ; preds = %bb12
  store i8 6, ptr %_0, align 1
  br label %bb85

bb16:                                             ; preds = %bb14
  %_19 = icmp eq i32 %ek, 8
  br i1 %_19, label %bb17, label %bb18

bb15:                                             ; preds = %bb14
  store i8 7, ptr %_0, align 1
  br label %bb85

bb18:                                             ; preds = %bb16
  %_21 = icmp eq i32 %ek, 9
  br i1 %_21, label %bb19, label %bb20

bb17:                                             ; preds = %bb16
  store i8 8, ptr %_0, align 1
  br label %bb85

bb20:                                             ; preds = %bb18
  %_23 = icmp eq i32 %ek, 10
  br i1 %_23, label %bb21, label %bb22

bb19:                                             ; preds = %bb18
  store i8 9, ptr %_0, align 1
  br label %bb85

bb22:                                             ; preds = %bb20
  %_25 = icmp eq i32 %ek, 11
  br i1 %_25, label %bb23, label %bb24

bb21:                                             ; preds = %bb20
  store i8 10, ptr %_0, align 1
  br label %bb85

bb24:                                             ; preds = %bb22
  %_27 = icmp eq i32 %ek, 12
  br i1 %_27, label %bb25, label %bb26

bb23:                                             ; preds = %bb22
  store i8 11, ptr %_0, align 1
  br label %bb85

bb26:                                             ; preds = %bb24
  %_29 = icmp eq i32 %ek, 13
  br i1 %_29, label %bb27, label %bb28

bb25:                                             ; preds = %bb24
  store i8 12, ptr %_0, align 1
  br label %bb85

bb28:                                             ; preds = %bb26
  %_31 = icmp eq i32 %ek, 14
  br i1 %_31, label %bb29, label %bb30

bb27:                                             ; preds = %bb26
  store i8 13, ptr %_0, align 1
  br label %bb85

bb30:                                             ; preds = %bb28
  %_33 = icmp eq i32 %ek, 15
  br i1 %_33, label %bb31, label %bb32

bb29:                                             ; preds = %bb28
  store i8 14, ptr %_0, align 1
  br label %bb85

bb32:                                             ; preds = %bb30
  %_35 = icmp eq i32 %ek, 16
  br i1 %_35, label %bb33, label %bb34

bb31:                                             ; preds = %bb30
  store i8 15, ptr %_0, align 1
  br label %bb85

bb34:                                             ; preds = %bb32
  %_37 = icmp eq i32 %ek, 17
  br i1 %_37, label %bb35, label %bb36

bb33:                                             ; preds = %bb32
  store i8 16, ptr %_0, align 1
  br label %bb85

bb36:                                             ; preds = %bb34
  %_39 = icmp eq i32 %ek, 18
  br i1 %_39, label %bb37, label %bb38

bb35:                                             ; preds = %bb34
  store i8 17, ptr %_0, align 1
  br label %bb85

bb38:                                             ; preds = %bb36
  %_41 = icmp eq i32 %ek, 19
  br i1 %_41, label %bb39, label %bb40

bb37:                                             ; preds = %bb36
  store i8 18, ptr %_0, align 1
  br label %bb85

bb40:                                             ; preds = %bb38
  %_43 = icmp eq i32 %ek, 20
  br i1 %_43, label %bb41, label %bb42

bb39:                                             ; preds = %bb38
  store i8 19, ptr %_0, align 1
  br label %bb85

bb42:                                             ; preds = %bb40
  %_45 = icmp eq i32 %ek, 21
  br i1 %_45, label %bb43, label %bb44

bb41:                                             ; preds = %bb40
  store i8 20, ptr %_0, align 1
  br label %bb85

bb44:                                             ; preds = %bb42
  %_47 = icmp eq i32 %ek, 22
  br i1 %_47, label %bb45, label %bb46

bb43:                                             ; preds = %bb42
  store i8 21, ptr %_0, align 1
  br label %bb85

bb46:                                             ; preds = %bb44
  %_49 = icmp eq i32 %ek, 23
  br i1 %_49, label %bb47, label %bb48

bb45:                                             ; preds = %bb44
  store i8 22, ptr %_0, align 1
  br label %bb85

bb48:                                             ; preds = %bb46
  %_51 = icmp eq i32 %ek, 24
  br i1 %_51, label %bb49, label %bb50

bb47:                                             ; preds = %bb46
  store i8 23, ptr %_0, align 1
  br label %bb85

bb50:                                             ; preds = %bb48
  %_53 = icmp eq i32 %ek, 25
  br i1 %_53, label %bb51, label %bb52

bb49:                                             ; preds = %bb48
  store i8 24, ptr %_0, align 1
  br label %bb85

bb52:                                             ; preds = %bb50
  %_55 = icmp eq i32 %ek, 26
  br i1 %_55, label %bb53, label %bb54

bb51:                                             ; preds = %bb50
  store i8 25, ptr %_0, align 1
  br label %bb85

bb54:                                             ; preds = %bb52
  %_57 = icmp eq i32 %ek, 27
  br i1 %_57, label %bb55, label %bb56

bb53:                                             ; preds = %bb52
  store i8 26, ptr %_0, align 1
  br label %bb85

bb56:                                             ; preds = %bb54
  %_59 = icmp eq i32 %ek, 28
  br i1 %_59, label %bb57, label %bb58

bb55:                                             ; preds = %bb54
  store i8 27, ptr %_0, align 1
  br label %bb85

bb58:                                             ; preds = %bb56
  %_61 = icmp eq i32 %ek, 29
  br i1 %_61, label %bb59, label %bb60

bb57:                                             ; preds = %bb56
  store i8 28, ptr %_0, align 1
  br label %bb85

bb60:                                             ; preds = %bb58
  %_63 = icmp eq i32 %ek, 30
  br i1 %_63, label %bb61, label %bb62

bb59:                                             ; preds = %bb58
  store i8 29, ptr %_0, align 1
  br label %bb85

bb62:                                             ; preds = %bb60
  %_65 = icmp eq i32 %ek, 31
  br i1 %_65, label %bb63, label %bb64

bb61:                                             ; preds = %bb60
  store i8 30, ptr %_0, align 1
  br label %bb85

bb64:                                             ; preds = %bb62
  %_67 = icmp eq i32 %ek, 32
  br i1 %_67, label %bb65, label %bb66

bb63:                                             ; preds = %bb62
  store i8 31, ptr %_0, align 1
  br label %bb85

bb66:                                             ; preds = %bb64
  %_69 = icmp eq i32 %ek, 33
  br i1 %_69, label %bb67, label %bb68

bb65:                                             ; preds = %bb64
  store i8 32, ptr %_0, align 1
  br label %bb85

bb68:                                             ; preds = %bb66
  %_71 = icmp eq i32 %ek, 34
  br i1 %_71, label %bb69, label %bb70

bb67:                                             ; preds = %bb66
  store i8 33, ptr %_0, align 1
  br label %bb85

bb70:                                             ; preds = %bb68
  %_73 = icmp eq i32 %ek, 35
  br i1 %_73, label %bb71, label %bb72

bb69:                                             ; preds = %bb68
  store i8 34, ptr %_0, align 1
  br label %bb85

bb72:                                             ; preds = %bb70
  %_75 = icmp eq i32 %ek, 40
  br i1 %_75, label %bb73, label %bb74

bb71:                                             ; preds = %bb70
  store i8 35, ptr %_0, align 1
  br label %bb85

bb74:                                             ; preds = %bb72
  %_77 = icmp eq i32 %ek, 37
  br i1 %_77, label %bb75, label %bb76

bb73:                                             ; preds = %bb72
  store i8 40, ptr %_0, align 1
  br label %bb85

bb76:                                             ; preds = %bb74
  %_79 = icmp eq i32 %ek, 36
  br i1 %_79, label %bb77, label %bb78

bb75:                                             ; preds = %bb74
  store i8 37, ptr %_0, align 1
  br label %bb85

bb78:                                             ; preds = %bb76
  %_81 = icmp eq i32 %ek, 38
  br i1 %_81, label %bb79, label %bb80

bb77:                                             ; preds = %bb76
  store i8 36, ptr %_0, align 1
  br label %bb85

bb80:                                             ; preds = %bb78
  %_83 = icmp eq i32 %ek, 39
  br i1 %_83, label %bb81, label %bb82

bb79:                                             ; preds = %bb78
  store i8 38, ptr %_0, align 1
  br label %bb85

bb82:                                             ; preds = %bb80
  %_85 = icmp eq i32 %ek, 41
  br i1 %_85, label %bb83, label %bb84

bb81:                                             ; preds = %bb80
  store i8 39, ptr %_0, align 1
  br label %bb85

bb84:                                             ; preds = %bb82
  store i8 42, ptr %_0, align 1
  br label %bb85

bb83:                                             ; preds = %bb82
  store i8 41, ptr %_0, align 1
  br label %bb85

bb85:                                             ; preds = %bb1, %bb3, %bb5, %bb7, %bb9, %bb11, %bb13, %bb15, %bb17, %bb19, %bb21, %bb23, %bb25, %bb27, %bb29, %bb31, %bb33, %bb35, %bb37, %bb39, %bb41, %bb43, %bb45, %bb47, %bb49, %bb51, %bb53, %bb55, %bb57, %bb59, %bb61, %bb63, %bb65, %bb67, %bb69, %bb71, %bb73, %bb75, %bb77, %bb79, %bb81, %bb83, %bb84
  %0 = load i8, ptr %_0, align 1
  ret i8 %0
}

; <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 %0) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
; invoke core::alloc::layout::Layout::is_size_align_valid
  %_3 = invoke zeroext i1 @_ZN4core5alloc6layout6Layout19is_size_align_valid17h9509355dc48d74e7E(i64 %size, i64 %align)
          to label %bb1 unwind label %terminate

terminate:                                        ; preds = %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_cannot_unwind
  call void @_ZN4core9panicking19panic_cannot_unwind17h85c6e55646eb04d5E() #24
  unreachable

bb1:                                              ; preds = %start
  br i1 %_3, label %bb2, label %bb3

bb3:                                              ; preds = %bb1
; call core::panicking::panic_nounwind_fmt
  call void @_ZN4core9panicking18panic_nounwind_fmt17h2987a0c8ccb716e5E(ptr @alloc_1be5ea12ba708d9a11b6e93a7d387a75, ptr inttoptr (i64 563 to ptr), i1 zeroext false, ptr align 8 %0) #30
  unreachable

bb2:                                              ; preds = %bb1
  ret void
}

; <core::ptr::non_null::NonNull<_>>::new_unchecked::precondition_check
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RNvNvMs1_NtNtCslH02haMvknO_4core3ptr8non_nullINtB7_7NonNullpE13new_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %ptr, ptr align 8 %0) unnamed_addr #4 {
start:
  %_6 = ptrtoint ptr %ptr to i64
  %_2 = icmp eq i64 %_6, 0
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
  ret void

bb1:                                              ; preds = %start
; call core::panicking::panic_nounwind_fmt
  call void @_ZN4core9panicking18panic_nounwind_fmt17h2987a0c8ccb716e5E(ptr @alloc_560a59ed819b9d9a5841f6e731c4c8e5, ptr inttoptr (i64 421 to ptr), i1 zeroext false, ptr align 8 %0) #30
  unreachable
}

; core::hint::unreachable_unchecked::precondition_check
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RNvNvNtCslH02haMvknO_4core4hint21unreachable_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(ptr align 8 %0) unnamed_addr #4 {
start:
; call core::panicking::panic_nounwind_fmt
  call void @_ZN4core9panicking18panic_nounwind_fmt17h2987a0c8ccb716e5E(ptr @alloc_75fb06c2453febd814e73f5f2e72ae38, ptr inttoptr (i64 399 to ptr), i1 zeroext false, ptr align 8 %0) #30
  unreachable
}

; core::slice::raw::from_raw_parts::precondition_check
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RNvNvNtNtCslH02haMvknO_4core5slice3raw14from_raw_parts18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %data, i64 %size, i64 %align, i64 %len, ptr align 8 %0) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
  %max_len = alloca [8 x i8], align 8
; invoke <*const ()>::is_aligned_to
  %_11 = invoke zeroext i1 @_RNvMNtNtCslH02haMvknO_4core3ptr9const_ptrPu13is_aligned_toCs1ZQ7WksYxcw_6thread(ptr %data, i64 %align)
          to label %bb8 unwind label %terminate

terminate:                                        ; preds = %panic, %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_cannot_unwind
  call void @_ZN4core9panicking19panic_cannot_unwind17h85c6e55646eb04d5E() #24
  unreachable

bb8:                                              ; preds = %start
  br i1 %_11, label %bb6, label %bb7

bb7:                                              ; preds = %bb8
  br label %bb4

bb6:                                              ; preds = %bb8
  %_13 = ptrtoint ptr %data to i64
  %_12 = icmp eq i64 %_13, 0
  %_5 = xor i1 %_12, true
  br i1 %_5, label %bb1, label %bb4

bb4:                                              ; preds = %bb6, %bb7
  br label %bb5

bb1:                                              ; preds = %bb6
  %_15 = icmp eq i64 %size, 0
  br i1 %_15, label %bb9, label %bb10

bb5:                                              ; preds = %bb3, %bb4
; call core::panicking::panic_nounwind_fmt
  call void @_ZN4core9panicking18panic_nounwind_fmt17h2987a0c8ccb716e5E(ptr @alloc_a28e8c8fd5088943a8b5d44af697ff83, ptr inttoptr (i64 559 to ptr), i1 zeroext false, ptr align 8 %0) #30
  unreachable

bb10:                                             ; preds = %bb1
  br i1 %_15, label %panic, label %bb11

bb9:                                              ; preds = %bb1
  store i64 -1, ptr %max_len, align 8
  br label %bb12

bb11:                                             ; preds = %bb10
  %2 = udiv i64 9223372036854775807, %size
  store i64 %2, ptr %max_len, align 8
  br label %bb12

panic:                                            ; preds = %bb10
; invoke core::panicking::panic_const::panic_const_div_by_zero
  invoke void @_ZN4core9panicking11panic_const23panic_const_div_by_zero17h864c62c6828889b7E(ptr align 8 @alloc_426d474d4431bfbc9d028e6c12bf917c) #23
          to label %unreachable unwind label %terminate

unreachable:                                      ; preds = %panic
  unreachable

bb12:                                             ; preds = %bb9, %bb11
  %3 = load i64, ptr %max_len, align 8
  %_7 = icmp ule i64 %len, %3
  br i1 %_7, label %bb2, label %bb3

bb3:                                              ; preds = %bb12
  br label %bb5

bb2:                                              ; preds = %bb12
  ret void
}

; core::slice::raw::from_raw_parts_mut::precondition_check
; Function Attrs: inlinehint nounwind nonlazybind uwtable
define internal void @_RNvNvNtNtCslH02haMvknO_4core5slice3raw18from_raw_parts_mut18precondition_checkCs1ZQ7WksYxcw_6thread(ptr %data, i64 %size, i64 %align, i64 %len, ptr align 8 %0) unnamed_addr #4 personality ptr @rust_eh_personality {
start:
  %max_len = alloca [8 x i8], align 8
; invoke <*const ()>::is_aligned_to
  %_11 = invoke zeroext i1 @_RNvMNtNtCslH02haMvknO_4core3ptr9const_ptrPu13is_aligned_toCs1ZQ7WksYxcw_6thread(ptr %data, i64 %align)
          to label %bb8 unwind label %terminate

terminate:                                        ; preds = %panic, %start
  %1 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_cannot_unwind
  call void @_ZN4core9panicking19panic_cannot_unwind17h85c6e55646eb04d5E() #24
  unreachable

bb8:                                              ; preds = %start
  br i1 %_11, label %bb6, label %bb7

bb7:                                              ; preds = %bb8
  br label %bb4

bb6:                                              ; preds = %bb8
  %_13 = ptrtoint ptr %data to i64
  %_12 = icmp eq i64 %_13, 0
  %_5 = xor i1 %_12, true
  br i1 %_5, label %bb1, label %bb4

bb4:                                              ; preds = %bb6, %bb7
  br label %bb5

bb1:                                              ; preds = %bb6
  %_15 = icmp eq i64 %size, 0
  br i1 %_15, label %bb9, label %bb10

bb5:                                              ; preds = %bb3, %bb4
; call core::panicking::panic_nounwind_fmt
  call void @_ZN4core9panicking18panic_nounwind_fmt17h2987a0c8ccb716e5E(ptr @alloc_5c1a2f972552229672fc942406cfc298, ptr inttoptr (i64 567 to ptr), i1 zeroext false, ptr align 8 %0) #30
  unreachable

bb10:                                             ; preds = %bb1
  br i1 %_15, label %panic, label %bb11

bb9:                                              ; preds = %bb1
  store i64 -1, ptr %max_len, align 8
  br label %bb12

bb11:                                             ; preds = %bb10
  %2 = udiv i64 9223372036854775807, %size
  store i64 %2, ptr %max_len, align 8
  br label %bb12

panic:                                            ; preds = %bb10
; invoke core::panicking::panic_const::panic_const_div_by_zero
  invoke void @_ZN4core9panicking11panic_const23panic_const_div_by_zero17h864c62c6828889b7E(ptr align 8 @alloc_426d474d4431bfbc9d028e6c12bf917c) #23
          to label %unreachable unwind label %terminate

unreachable:                                      ; preds = %panic
  unreachable

bb12:                                             ; preds = %bb9, %bb11
  %3 = load i64, ptr %max_len, align 8
  %_7 = icmp ule i64 %len, %3
  br i1 %_7, label %bb2, label %bb3

bb3:                                              ; preds = %bb12
  br label %bb5

bb2:                                              ; preds = %bb12
  ret void
}

; <&str as core::convert::AsRef<std::ffi::os_str::OsStr>>::as_ref
; Function Attrs: inlinehint nonlazybind uwtable
define internal { ptr, i64 } @_RNvXNtCslH02haMvknO_4core7convertReINtB2_5AsRefNtNtNtCs7dz5ZklJ0d7_3std3ffi6os_str5OsStrE6as_refCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %_2.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_2.1 = load i64, ptr %0, align 8
; call <str as core::convert::AsRef<std::ffi::os_str::OsStr>>::as_ref
  %1 = call { ptr, i64 } @_RNvXsW_NtNtCs7dz5ZklJ0d7_3std3ffi6os_streINtNtCslH02haMvknO_4core7convert5AsRefNtB5_5OsStrE6as_refCs1ZQ7WksYxcw_6thread(ptr align 1 %_2.0, i64 %_2.1) #25
  %_0.0 = extractvalue { ptr, i64 } %1, 0
  %_0.1 = extractvalue { ptr, i64 } %1, 1
  %2 = insertvalue { ptr, i64 } poison, ptr %_0.0, 0
  %3 = insertvalue { ptr, i64 } %2, i64 %_0.1, 1
  ret { ptr, i64 } %3
}

; <std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write>::write_str
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvXNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmtINtB2_7AdapterNtNtNtNtB6_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write9write_strCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 1 %s.0, i64 %s.1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %_3 = alloca [8 x i8], align 8
  %_0 = alloca [1 x i8], align 1
  %_7 = load ptr, ptr %self, align 8
; call <std::sys::stdio::unix::Stderr as std::io::Write>::write_all
  %1 = call ptr @_RNvYNtNtNtNtCs7dz5ZklJ0d7_3std3sys5stdio4unix6StderrNtNtBa_2io5Write9write_allCs1ZQ7WksYxcw_6thread(ptr align 1 %_7, ptr align 1 %s.0, i64 %s.1)
  store ptr %1, ptr %_3, align 8
  %2 = load ptr, ptr %_3, align 8
  %3 = ptrtoint ptr %2 to i64
  %4 = icmp eq i64 %3, 0
  %_5 = select i1 %4, i64 0, i64 1
  %5 = trunc nuw i64 %_5 to i1
  br i1 %5, label %bb3, label %bb4

bb3:                                              ; preds = %start
  %e = load ptr, ptr %_3, align 8
  %6 = getelementptr inbounds i8, ptr %self, i64 8
; invoke core::ptr::drop_in_place::<core::result::Result<(), std::io::error::Error>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorEECs1ZQ7WksYxcw_6thread(ptr align 8 %6)
          to label %bb5 unwind label %cleanup

bb4:                                              ; preds = %start
  store i8 0, ptr %_0, align 1
  br label %bb7

bb7:                                              ; preds = %bb5, %bb4
  %7 = load i8, ptr %_0, align 1
  %8 = trunc nuw i8 %7 to i1
  ret i1 %8

bb6:                                              ; preds = %cleanup
  %9 = getelementptr inbounds i8, ptr %self, i64 8
  %10 = load ptr, ptr %_3, align 8
  store ptr %10, ptr %9, align 8
  %11 = load ptr, ptr %0, align 8
  %12 = getelementptr inbounds i8, ptr %0, i64 8
  %13 = load i32, ptr %12, align 8
  %14 = insertvalue { ptr, i32 } poison, ptr %11, 0
  %15 = insertvalue { ptr, i32 } %14, i32 %13, 1
  resume { ptr, i32 } %15

cleanup:                                          ; preds = %bb3
  %16 = landingpad { ptr, i32 }
          cleanup
  %17 = extractvalue { ptr, i32 } %16, 0
  %18 = extractvalue { ptr, i32 } %16, 1
  store ptr %17, ptr %0, align 8
  %19 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %18, ptr %19, align 8
  br label %bb6

bb5:                                              ; preds = %bb3
  %20 = getelementptr inbounds i8, ptr %self, i64 8
  %21 = load ptr, ptr %_3, align 8
  store ptr %21, ptr %20, align 8
  store i8 1, ptr %_0, align 1
  br label %bb7

bb2:                                              ; No predecessors!
  unreachable
}

; <&alloc::alloc::Global as core::alloc::Allocator>::deallocate
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs0_NtCslH02haMvknO_4core5allocRNtNtCshQKOepsJxml_5alloc5alloc6GlobalNtB5_9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr %ptr, i64 %layout.0, i64 %layout.1) unnamed_addr #1 {
start:
  %_4 = load ptr, ptr %self, align 8
; call <alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs_NtCshQKOepsJxml_5alloc5allocNtB4_6GlobalNtNtCslH02haMvknO_4core5alloc9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 1 %_4, ptr %ptr, i64 %layout.0, i64 %layout.1) #25
  ret void
}

; <std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB5_6PacketuENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %0 = alloca [16 x i8], align 8
  %1 = alloca [4 x i8], align 4
  %data = alloca [16 x i8], align 8
  %_12 = alloca [8 x i8], align 8
  %_11 = alloca [0 x i8], align 1
  %_6 = alloca [16 x i8], align 8
  %unhandled_panic = alloca [1 x i8], align 1
  %2 = getelementptr inbounds i8, ptr %self, i64 8
  %_5 = load i64, ptr %2, align 8
  %3 = trunc nuw i64 %_5 to i1
  br i1 %3, label %bb2, label %bb1

bb2:                                              ; preds = %start
  %4 = getelementptr inbounds i8, ptr %self, i64 8
  %5 = getelementptr inbounds i8, ptr %4, i64 8
  %6 = load ptr, ptr %5, align 8
  %7 = getelementptr inbounds i8, ptr %5, i64 8
  %8 = load ptr, ptr %7, align 8
  %9 = ptrtoint ptr %6 to i64
  %10 = icmp eq i64 %9, 0
  %_4 = select i1 %10, i64 0, i64 1
  %11 = icmp eq i64 %_4, 1
  %12 = zext i1 %11 to i8
  store i8 %12, ptr %unhandled_panic, align 1
  br label %bb3

bb1:                                              ; preds = %start
  store i8 0, ptr %unhandled_panic, align 1
  br label %bb3

bb3:                                              ; preds = %bb1, %bb2
  %_9 = getelementptr inbounds i8, ptr %self, i64 8
  store ptr %_9, ptr %data, align 8
  %13 = call i32 @__rust_try(ptr @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind7do_callINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNvXs0_NtNtB6_6thread9lifecycleINtB23_6PacketuENtNtNtB11_3ops4drop4Drop4drop0EuECs1ZQ7WksYxcw_6thread, ptr %data, ptr @_RINvNvNtCs7dz5ZklJ0d7_3std9panicking12catch_unwind8do_catchINtNtNtCslH02haMvknO_4core5panic11unwind_safe16AssertUnwindSafeNCNvXs0_NtNtB6_6thread9lifecycleINtB24_6PacketuENtNtNtB12_3ops4drop4Drop4drop0EuECs1ZQ7WksYxcw_6thread)
  store i32 %13, ptr %1, align 4
  %_25 = load i32, ptr %1, align 4
  %_24 = icmp eq i32 %_25, 0
  br i1 %_24, label %bb15, label %bb16

bb16:                                             ; preds = %bb3
  %slot.0 = load ptr, ptr %data, align 8
  %14 = getelementptr inbounds i8, ptr %data, i64 8
  %slot.1 = load ptr, ptr %14, align 8
  store ptr %slot.0, ptr %_6, align 8
  %15 = getelementptr inbounds i8, ptr %_6, i64 8
  store ptr %slot.1, ptr %15, align 8
  br label %bb17

bb15:                                             ; preds = %bb3
  %16 = load ptr, ptr @anon.bb1184291e2227056541f41645732bac.0, align 8
  %17 = load ptr, ptr getelementptr inbounds (i8, ptr @anon.bb1184291e2227056541f41645732bac.0, i64 8), align 8
  store ptr %16, ptr %_6, align 8
  %18 = getelementptr inbounds i8, ptr %_6, i64 8
  store ptr %17, ptr %18, align 8
  br label %bb17

bb17:                                             ; preds = %bb15, %bb16
  %19 = load ptr, ptr %_6, align 8
  %20 = getelementptr inbounds i8, ptr %_6, i64 8
  %21 = load ptr, ptr %20, align 8
  %22 = ptrtoint ptr %19 to i64
  %23 = icmp eq i64 %22, 0
  %_10 = select i1 %23, i64 0, i64 1
  %24 = trunc nuw i64 %_10 to i1
  br i1 %24, label %bb4, label %bb7

bb4:                                              ; preds = %bb17
; invoke <std::sys::stdio::unix::Stderr as std::io::Write>::write_fmt
  %25 = invoke ptr @_RNvYNtNtNtNtCs7dz5ZklJ0d7_3std3sys5stdio4unix6StderrNtNtBa_2io5Write9write_fmtCs1ZQ7WksYxcw_6thread(ptr align 1 %_11, ptr @alloc_58f213f5b48e0bea76ba0b429606a6b5, ptr inttoptr (i64 125 to ptr))
          to label %bb5 unwind label %cleanup

bb7:                                              ; preds = %bb17
; call core::ptr::drop_in_place::<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_6)
  %26 = load ptr, ptr %self, align 8
  %27 = ptrtoint ptr %26 to i64
  %28 = icmp eq i64 %27, 0
  %_16 = select i1 %28, i64 0, i64 1
  %29 = trunc nuw i64 %_16 to i1
  br i1 %29, label %bb9, label %bb11

bb12:                                             ; preds = %cleanup
; invoke core::ptr::drop_in_place::<core::result::Result<(), alloc::boxed::Box<dyn core::any::Any + core::marker::Send>>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuINtNtCshQKOepsJxml_5alloc5boxed3BoxDNtNtB4_3any3AnyNtNtB4_6marker4SendEL_EEECs1ZQ7WksYxcw_6thread(ptr align 8 %_6) #22
          to label %bb13 unwind label %terminate

cleanup:                                          ; preds = %bb6, %bb5, %bb4
  %30 = landingpad { ptr, i32 }
          cleanup
  %31 = extractvalue { ptr, i32 } %30, 0
  %32 = extractvalue { ptr, i32 } %30, 1
  store ptr %31, ptr %0, align 8
  %33 = getelementptr inbounds i8, ptr %0, i64 8
  store i32 %32, ptr %33, align 8
  br label %bb12

bb5:                                              ; preds = %bb4
  store ptr %25, ptr %_12, align 8
; invoke core::ptr::drop_in_place::<core::result::Result<(), std::io::error::Error>>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtB4_6result6ResultuNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorEECs1ZQ7WksYxcw_6thread(ptr align 8 %_12)
          to label %bb6 unwind label %cleanup

bb6:                                              ; preds = %bb5
; invoke std::process::abort
  invoke void @_ZN3std7process5abort17hd6968eb6070d272fE() #23
          to label %unreachable unwind label %cleanup

unreachable:                                      ; preds = %bb6
  unreachable

terminate:                                        ; preds = %bb12
  %34 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable

bb13:                                             ; preds = %bb12
  %35 = load ptr, ptr %0, align 8
  %36 = getelementptr inbounds i8, ptr %0, i64 8
  %37 = load i32, ptr %36, align 8
  %38 = insertvalue { ptr, i32 } poison, ptr %35, 0
  %39 = insertvalue { ptr, i32 } %38, i32 %37, 1
  resume { ptr, i32 } %39

bb9:                                              ; preds = %bb7
  %_39 = load ptr, ptr %self, align 8
  %_19 = getelementptr inbounds i8, ptr %_39, i64 16
  %40 = load i8, ptr %unhandled_panic, align 1
  %41 = trunc nuw i8 %40 to i1
; call std::thread::scoped::ScopeData::decrement_num_running_threads
  call void @_ZN3std6thread6scoped9ScopeData29decrement_num_running_threads17hf2e179f39579bc04E(ptr align 8 %_19, i1 zeroext %41)
  br label %bb11

bb11:                                             ; preds = %bb9, %bb7
  ret void

bb18:                                             ; No predecessors!
  unreachable
}

; <alloc::raw_vec::RawVec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXs1_NtCshQKOepsJxml_5alloc7raw_vecINtB5_6RawVecINtNtB7_5boxed3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtB1c_6marker4SendEL_EENtNtB1a_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 {
start:
; call alloc::raw_vec::RawVecInner<A>::deallocate
  call void @"_ZN5alloc7raw_vec20RawVecInner$LT$A$GT$10deallocate17hda49e5f4706e2450E"(ptr align 8 %self, i64 8, i64 16)
  ret void
}

; <std::io::error::repr_bitpacked::Repr as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs1_NtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpackedNtB5_4ReprNtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %_2 = alloca [16 x i8], align 8
  %_3 = load ptr, ptr %self, align 8
; call std::io::error::repr_bitpacked::decode_repr::<alloc::boxed::Box<std::io::error::Custom>, <std::io::error::repr_bitpacked::Repr as core::ops::drop::Drop>::drop::{closure#0}>
  call void @_RINvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked11decode_reprINtNtCshQKOepsJxml_5alloc5boxed3BoxNtB4_6CustomENCNvXs1_B2_NtB2_4ReprNtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0ECs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_2, ptr %_3) #25
; call core::ptr::drop_in_place::<std::io::error::ErrorData<alloc::boxed::Box<std::io::error::Custom>>>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeINtNtNtCs7dz5ZklJ0d7_3std2io5error9ErrorDataINtNtCshQKOepsJxml_5alloc5boxed3BoxNtBJ_6CustomEEECs1ZQ7WksYxcw_6thread(ptr align 8 %_2)
  ret void
}

; <&dyn core::fmt::Debug as core::fmt::Debug>::fmt
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvXs1g_NtCslH02haMvknO_4core3fmtRDNtB6_5DebugEL_Bx_3fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 8 %f) unnamed_addr #0 {
start:
  %_3.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_3.1 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %_3.1, i64 24
  %2 = load ptr, ptr %1, align 8, !invariant.load !4, !nonnull !4
  %_0 = call zeroext i1 %2(ptr align 1 %_3.0, ptr align 8 %f) #25
  ret i1 %_0
}

; <&alloc::sync::Arc<i32> as core::fmt::Debug>::fmt
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvXs1g_NtCslH02haMvknO_4core3fmtRINtNtCshQKOepsJxml_5alloc4sync3ArclENtB6_5Debug3fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 8 %f) unnamed_addr #0 {
start:
  %_3 = load ptr, ptr %self, align 8
; call <alloc::sync::Arc<i32> as core::fmt::Debug>::fmt
  %_0 = call zeroext i1 @_RNvXsW_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclENtNtCslH02haMvknO_4core3fmt5Debug3fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %_3, ptr align 8 %f)
  ret i1 %_0
}

; <alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtBP_6marker4SendEL_ENtNtBN_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %ptr.0 = load ptr, ptr %self, align 8
  %2 = getelementptr inbounds i8, ptr %self, i64 8
  %ptr.1 = load ptr, ptr %2, align 8
  %3 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %4 = load i64, ptr %3, align 8, !invariant.load !4
  %5 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %6 = load i64, ptr %5, align 8, !invariant.load !4
  store i64 %4, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  %7 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %8 = load i64, ptr %7, align 8, !invariant.load !4
  %9 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %10 = load i64, ptr %9, align 8, !invariant.load !4
  store i64 %10, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb6

bb6:                                              ; preds = %start
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb7

bb7:                                              ; preds = %bb6
  %_5 = icmp ne i64 %size, 0
  br i1 %_5, label %bb1, label %bb3

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_8 = getelementptr inbounds i8, ptr %self, i64 16
; call <alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs_NtCshQKOepsJxml_5alloc5allocNtB4_6GlobalNtNtCslH02haMvknO_4core5alloc9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 1 %_8, ptr %ptr.0, i64 %align, i64 %size) #25
  br label %bb3
}

; <alloc::boxed::Box<dyn core::any::Any + core::marker::Send> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core3any3AnyNtNtBM_6marker4SendEL_ENtNtNtBM_3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %ptr.0 = load ptr, ptr %self, align 8
  %2 = getelementptr inbounds i8, ptr %self, i64 8
  %ptr.1 = load ptr, ptr %2, align 8
  %3 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %4 = load i64, ptr %3, align 8, !invariant.load !4
  %5 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %6 = load i64, ptr %5, align 8, !invariant.load !4
  store i64 %4, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  %7 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %8 = load i64, ptr %7, align 8, !invariant.load !4
  %9 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %10 = load i64, ptr %9, align 8, !invariant.load !4
  store i64 %10, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb6

bb6:                                              ; preds = %start
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb7

bb7:                                              ; preds = %bb6
  %_5 = icmp ne i64 %size, 0
  br i1 %_5, label %bb1, label %bb3

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_8 = getelementptr inbounds i8, ptr %self, i64 16
; call <alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs_NtCshQKOepsJxml_5alloc5allocNtB4_6GlobalNtNtCslH02haMvknO_4core5alloc9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 1 %_8, ptr %ptr.0, i64 %align, i64 %size) #25
  br label %bb3
}

; <alloc::boxed::Box<dyn core::error::Error + core::marker::Send + core::marker::Sync> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core5error5ErrorNtNtBM_6marker4SendNtB1j_4SyncEL_ENtNtNtBM_3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %ptr.0 = load ptr, ptr %self, align 8
  %2 = getelementptr inbounds i8, ptr %self, i64 8
  %ptr.1 = load ptr, ptr %2, align 8
  %3 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %4 = load i64, ptr %3, align 8, !invariant.load !4
  %5 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %6 = load i64, ptr %5, align 8, !invariant.load !4
  store i64 %4, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  %7 = getelementptr inbounds i8, ptr %ptr.1, i64 8
  %8 = load i64, ptr %7, align 8, !invariant.load !4
  %9 = getelementptr inbounds i8, ptr %ptr.1, i64 16
  %10 = load i64, ptr %9, align 8, !invariant.load !4
  store i64 %10, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb6

bb6:                                              ; preds = %start
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb7

bb7:                                              ; preds = %bb6
  %_5 = icmp ne i64 %size, 0
  br i1 %_5, label %bb1, label %bb3

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_8 = getelementptr inbounds i8, ptr %self, i64 16
; call <alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs_NtCshQKOepsJxml_5alloc5allocNtB4_6GlobalNtNtCslH02haMvknO_4core5alloc9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 1 %_8, ptr %ptr.0, i64 %align, i64 %size) #25
  br label %bb3
}

; <alloc::boxed::Box<std::io::error::Custom> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs8_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxNtNtNtCs7dz5ZklJ0d7_3std2io5error6CustomENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %ptr = load ptr, ptr %self, align 8
  store i64 24, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  store i64 8, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb6

bb6:                                              ; preds = %start
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb7

bb7:                                              ; preds = %bb6
  %_5 = icmp ne i64 %size, 0
  br i1 %_5, label %bb1, label %bb3

bb3:                                              ; preds = %bb1, %bb7
  ret void

bb1:                                              ; preds = %bb7
  %_8 = getelementptr inbounds i8, ptr %self, i64 8
; call <alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs_NtCshQKOepsJxml_5alloc5allocNtB4_6GlobalNtNtCslH02haMvknO_4core5alloc9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 1 %_8, ptr %ptr, i64 %align, i64 %size) #25
  br label %bb3
}

; <alloc::sync::Arc<std::thread::lifecycle::Packet<()>> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %_11 = load ptr, ptr %self, align 8
  %1 = atomicrmw sub ptr %_11, i64 1 release, align 8
  store i64 %1, ptr %0, align 8
  %_3 = load i64, ptr %0, align 8
  %_2 = icmp ne i64 %_3, 1
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
; call <alloc::sync::Arc<std::thread::lifecycle::Packet<()>>>::drop_slow
  call void @_RNvMsn_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuEE9drop_slowCs1ZQ7WksYxcw_6thread(ptr align 8 %self) #28
  br label %bb4

bb1:                                              ; preds = %start
  br label %bb4

bb4:                                              ; preds = %bb1, %bb2
  ret void
}

; <alloc::sync::Arc<std::thread::scoped::ScopeData> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %_11 = load ptr, ptr %self, align 8
  %1 = atomicrmw sub ptr %_11, i64 1 release, align 8
  store i64 %1, ptr %0, align 8
  %_3 = load i64, ptr %0, align 8
  %_2 = icmp ne i64 %_3, 1
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
; call <alloc::sync::Arc<std::thread::scoped::ScopeData>>::drop_slow
  call void @_RNvMsn_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataE9drop_slowCs1ZQ7WksYxcw_6thread(ptr align 8 %self) #28
  br label %bb4

bb1:                                              ; preds = %start
  br label %bb4

bb4:                                              ; preds = %bb1, %bb2
  ret void
}

; <alloc::sync::Arc<std::thread::thread::Inner, std::alloc::System> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread6thread5InnerNtNtBM_5alloc6SystemENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %_11 = load ptr, ptr %self, align 8
  %1 = atomicrmw sub ptr %_11, i64 1 release, align 8
  store i64 %1, ptr %0, align 8
  %_3 = load i64, ptr %0, align 8
  %_2 = icmp ne i64 %_3, 1
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
; call alloc::sync::Arc<T,A>::drop_slow
  call void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h6cc47f6f4a66ff67E"(ptr align 8 %self) #28
  br label %bb4

bb1:                                              ; preds = %start
  br label %bb4

bb4:                                              ; preds = %bb1, %bb2
  ret void
}

; <alloc::sync::Arc<std::thread::spawnhook::SpawnHook> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArcNtNtNtCs7dz5ZklJ0d7_3std6thread9spawnhook9SpawnHookENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %_11 = load ptr, ptr %self, align 8
  %1 = atomicrmw sub ptr %_11, i64 1 release, align 8
  store i64 %1, ptr %0, align 8
  %_3 = load i64, ptr %0, align 8
  %_2 = icmp ne i64 %_3, 1
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
; call alloc::sync::Arc<T,A>::drop_slow
  call void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h574b32537543db1fE"(ptr align 8 %self) #28
  br label %bb4

bb1:                                              ; preds = %start
  br label %bb4

bb4:                                              ; preds = %bb1, %bb2
  ret void
}

; <alloc::sync::Arc<i32> as core::ops::drop::Drop>::drop
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsE_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %0 = alloca [8 x i8], align 8
  %_11 = load ptr, ptr %self, align 8
  %1 = atomicrmw sub ptr %_11, i64 1 release, align 8
  store i64 %1, ptr %0, align 8
  %_3 = load i64, ptr %0, align 8
  %_2 = icmp ne i64 %_3, 1
  br i1 %_2, label %bb1, label %bb2

bb2:                                              ; preds = %start
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
; call <alloc::sync::Arc<i32>>::drop_slow
  call void @_RNvMsn_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclE9drop_slowCs1ZQ7WksYxcw_6thread(ptr align 8 %self) #28
  br label %bb4

bb1:                                              ; preds = %start
  br label %bb4

bb4:                                              ; preds = %bb1, %bb2
  ret void
}

; <alloc::sync::Weak<std::thread::lifecycle::Packet<()>, &alloc::alloc::Global> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXsO_NtCshQKOepsJxml_5alloc4syncINtB5_4WeakINtNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle6PacketuERNtNtB7_5alloc6GlobalENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %2 = alloca [8 x i8], align 8
  %_2 = alloca [16 x i8], align 8
  %self1 = load ptr, ptr %self, align 8
  %_22 = ptrtoint ptr %self1 to i64
  %_17 = icmp eq i64 %_22, -1
  br i1 %_17, label %bb7, label %bb8

bb8:                                              ; preds = %start
  %_21 = getelementptr inbounds i8, ptr %self1, i64 8
  store ptr %_21, ptr %_2, align 8
  %3 = getelementptr inbounds i8, ptr %_2, i64 8
  store ptr %self1, ptr %3, align 8
  %inner = load ptr, ptr %_2, align 8
  %4 = getelementptr inbounds i8, ptr %_2, i64 8
  %inner2 = load ptr, ptr %4, align 8
  %5 = atomicrmw sub ptr %inner, i64 1 release, align 8
  store i64 %5, ptr %2, align 8
  %_4 = load i64, ptr %2, align 8
  %_3 = icmp eq i64 %_4, 1
  br i1 %_3, label %bb1, label %bb4

bb7:                                              ; preds = %start
  br label %bb6

bb4:                                              ; preds = %bb8
  br label %bb5

bb1:                                              ; preds = %bb8
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
  %_9 = getelementptr inbounds i8, ptr %self, i64 8
  %self3 = load ptr, ptr %self, align 8
  %self4 = load ptr, ptr %self, align 8
  store i64 48, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  store i64 8, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb12

bb5:                                              ; preds = %bb13, %bb4
  br label %bb6

bb12:                                             ; preds = %bb1
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb13

bb13:                                             ; preds = %bb12
; call <&alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs0_NtCslH02haMvknO_4core5allocRNtNtCshQKOepsJxml_5alloc5alloc6GlobalNtB5_9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 8 %_9, ptr %self3, i64 %align, i64 %size) #25
  br label %bb5

bb6:                                              ; preds = %bb7, %bb5
  ret void
}

; <alloc::sync::Weak<std::thread::scoped::ScopeData, &alloc::alloc::Global> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXsO_NtCshQKOepsJxml_5alloc4syncINtB5_4WeakNtNtNtCs7dz5ZklJ0d7_3std6thread6scoped9ScopeDataRNtNtB7_5alloc6GlobalENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %2 = alloca [8 x i8], align 8
  %_2 = alloca [16 x i8], align 8
  %self1 = load ptr, ptr %self, align 8
  %_22 = ptrtoint ptr %self1 to i64
  %_17 = icmp eq i64 %_22, -1
  br i1 %_17, label %bb7, label %bb8

bb8:                                              ; preds = %start
  %_21 = getelementptr inbounds i8, ptr %self1, i64 8
  store ptr %_21, ptr %_2, align 8
  %3 = getelementptr inbounds i8, ptr %_2, i64 8
  store ptr %self1, ptr %3, align 8
  %inner = load ptr, ptr %_2, align 8
  %4 = getelementptr inbounds i8, ptr %_2, i64 8
  %inner2 = load ptr, ptr %4, align 8
  %5 = atomicrmw sub ptr %inner, i64 1 release, align 8
  store i64 %5, ptr %2, align 8
  %_4 = load i64, ptr %2, align 8
  %_3 = icmp eq i64 %_4, 1
  br i1 %_3, label %bb1, label %bb4

bb7:                                              ; preds = %start
  br label %bb6

bb4:                                              ; preds = %bb8
  br label %bb5

bb1:                                              ; preds = %bb8
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
  %_9 = getelementptr inbounds i8, ptr %self, i64 8
  %self3 = load ptr, ptr %self, align 8
  %self4 = load ptr, ptr %self, align 8
  store i64 40, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  store i64 8, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb12

bb5:                                              ; preds = %bb13, %bb4
  br label %bb6

bb12:                                             ; preds = %bb1
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb13

bb13:                                             ; preds = %bb12
; call <&alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs0_NtCslH02haMvknO_4core5allocRNtNtCshQKOepsJxml_5alloc5alloc6GlobalNtB5_9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 8 %_9, ptr %self3, i64 %align, i64 %size) #25
  br label %bb5

bb6:                                              ; preds = %bb7, %bb5
  ret void
}

; <alloc::sync::Weak<i32, &alloc::alloc::Global> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXsO_NtCshQKOepsJxml_5alloc4syncINtB5_4WeaklRNtNtB7_5alloc6GlobalENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 {
start:
  %0 = alloca [8 x i8], align 8
  %1 = alloca [8 x i8], align 8
  %2 = alloca [8 x i8], align 8
  %_2 = alloca [16 x i8], align 8
  %self1 = load ptr, ptr %self, align 8
  %_22 = ptrtoint ptr %self1 to i64
  %_17 = icmp eq i64 %_22, -1
  br i1 %_17, label %bb7, label %bb8

bb8:                                              ; preds = %start
  %_21 = getelementptr inbounds i8, ptr %self1, i64 8
  store ptr %_21, ptr %_2, align 8
  %3 = getelementptr inbounds i8, ptr %_2, i64 8
  store ptr %self1, ptr %3, align 8
  %inner = load ptr, ptr %_2, align 8
  %4 = getelementptr inbounds i8, ptr %_2, i64 8
  %inner2 = load ptr, ptr %4, align 8
  %5 = atomicrmw sub ptr %inner, i64 1 release, align 8
  store i64 %5, ptr %2, align 8
  %_4 = load i64, ptr %2, align 8
  %_3 = icmp eq i64 %_4, 1
  br i1 %_3, label %bb1, label %bb4

bb7:                                              ; preds = %start
  br label %bb6

bb4:                                              ; preds = %bb8
  br label %bb5

bb1:                                              ; preds = %bb8
; call core::sync::atomic::fence
  call void @_RNvNtNtCslH02haMvknO_4core4sync6atomic5fenceCs1ZQ7WksYxcw_6thread(i8 2) #25
  %_9 = getelementptr inbounds i8, ptr %self, i64 8
  %self3 = load ptr, ptr %self, align 8
  %self4 = load ptr, ptr %self, align 8
  store i64 24, ptr %1, align 8
  %size = load i64, ptr %1, align 8
  store i64 8, ptr %0, align 8
  %align = load i64, ptr %0, align 8
  br label %bb12

bb5:                                              ; preds = %bb13, %bb4
  br label %bb6

bb12:                                             ; preds = %bb1
; call <core::alloc::layout::Layout>::from_size_align_unchecked::precondition_check
  call void @_RNvNvMNtNtCslH02haMvknO_4core5alloc6layoutNtB4_6Layout25from_size_align_unchecked18precondition_checkCs1ZQ7WksYxcw_6thread(i64 %size, i64 %align, ptr align 8 @alloc_871683adb80b56bbf08e28db80245617) #26
  br label %bb13

bb13:                                             ; preds = %bb12
; call <&alloc::alloc::Global as core::alloc::Allocator>::deallocate
  call void @_RNvXs0_NtCslH02haMvknO_4core5allocRNtNtCshQKOepsJxml_5alloc5alloc6GlobalNtB5_9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 8 %_9, ptr %self3, i64 %align, i64 %size) #25
  br label %bb5

bb6:                                              ; preds = %bb7, %bb5
  ret void
}

; <i32 as core::fmt::Debug>::fmt
; Function Attrs: inlinehint nonlazybind uwtable
define internal zeroext i1 @_RNvXsQ_NtNtCslH02haMvknO_4core3fmt3numlNtB7_5Debug3fmtCs1ZQ7WksYxcw_6thread(ptr align 4 %self, ptr align 8 %f) unnamed_addr #1 {
start:
  %_0 = alloca [1 x i8], align 1
  %0 = getelementptr inbounds i8, ptr %f, i64 16
  %_6 = load i32, ptr %0, align 8
  %_5 = and i32 %_6, 33554432
  %_3 = icmp ne i32 %_5, 0
  br i1 %_3, label %bb1, label %bb2

bb2:                                              ; preds = %start
  %1 = getelementptr inbounds i8, ptr %f, i64 16
  %_8 = load i32, ptr %1, align 8
  %_7 = and i32 %_8, 67108864
  %_4 = icmp ne i32 %_7, 0
  br i1 %_4, label %bb3, label %bb4

bb1:                                              ; preds = %start
; call core::fmt::num::<impl core::fmt::LowerHex for i32>::fmt
  %2 = call zeroext i1 @"_ZN4core3fmt3num53_$LT$impl$u20$core..fmt..LowerHex$u20$for$u20$i32$GT$3fmt17h7bb896793fa7324aE"(ptr align 4 %self, ptr align 8 %f)
  %3 = zext i1 %2 to i8
  store i8 %3, ptr %_0, align 1
  br label %bb6

bb4:                                              ; preds = %bb2
; call core::fmt::num::imp::<impl core::fmt::Display for i32>::fmt
  %4 = call zeroext i1 @"_ZN4core3fmt3num3imp52_$LT$impl$u20$core..fmt..Display$u20$for$u20$i32$GT$3fmt17hf8230ed633873c22E"(ptr align 4 %self, ptr align 8 %f)
  %5 = zext i1 %4 to i8
  store i8 %5, ptr %_0, align 1
  br label %bb5

bb3:                                              ; preds = %bb2
; call core::fmt::num::<impl core::fmt::UpperHex for i32>::fmt
  %6 = call zeroext i1 @"_ZN4core3fmt3num53_$LT$impl$u20$core..fmt..UpperHex$u20$for$u20$i32$GT$3fmt17hbe824f8673384f38E"(ptr align 4 %self, ptr align 8 %f)
  %7 = zext i1 %6 to i8
  store i8 %7, ptr %_0, align 1
  br label %bb5

bb5:                                              ; preds = %bb3, %bb4
  br label %bb6

bb6:                                              ; preds = %bb1, %bb5
  %8 = load i8, ptr %_0, align 1
  %9 = trunc nuw i8 %8 to i1
  ret i1 %9
}

; <alloc::sync::Arc<i32> as core::fmt::Debug>::fmt
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvXsW_NtCshQKOepsJxml_5alloc4syncINtB5_3ArclENtNtCslH02haMvknO_4core3fmt5Debug3fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 8 %f) unnamed_addr #0 {
start:
  %_5 = load ptr, ptr %self, align 8
  %_3 = getelementptr inbounds i8, ptr %_5, i64 16
; call <i32 as core::fmt::Debug>::fmt
  %_0 = call zeroext i1 @_RNvXsQ_NtNtCslH02haMvknO_4core3fmt3numlNtB7_5Debug3fmtCs1ZQ7WksYxcw_6thread(ptr align 4 %_3, ptr align 8 %f) #25
  ret i1 %_0
}

; <str as core::convert::AsRef<std::ffi::os_str::OsStr>>::as_ref
; Function Attrs: inlinehint nonlazybind uwtable
define internal { ptr, i64 } @_RNvXsW_NtNtCs7dz5ZklJ0d7_3std3ffi6os_streINtNtCslH02haMvknO_4core7convert5AsRefNtB5_5OsStrE6as_refCs1ZQ7WksYxcw_6thread(ptr align 1 %self.0, i64 %self.1) unnamed_addr #1 {
start:
  %0 = insertvalue { ptr, i64 } poison, ptr %self.0, 0
  %1 = insertvalue { ptr, i64 } %0, i64 %self.1, 1
  ret { ptr, i64 } %1
}

; <() as std::process::Termination>::report
; Function Attrs: inlinehint nonlazybind uwtable
define internal i8 @_RNvXsZ_NtCs7dz5ZklJ0d7_3std7processuNtB5_11Termination6reportCs1ZQ7WksYxcw_6thread() unnamed_addr #1 {
start:
  ret i8 0
}

; <alloc::alloc::Global as core::alloc::Allocator>::deallocate
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXs_NtCshQKOepsJxml_5alloc5allocNtB4_6GlobalNtNtCslH02haMvknO_4core5alloc9Allocator10deallocateCs1ZQ7WksYxcw_6thread(ptr align 1 %self, ptr %ptr, i64 %layout.0, i64 %layout.1) unnamed_addr #1 {
start:
  %_4 = icmp ne i64 %layout.1, 0
  br i1 %_4, label %bb1, label %bb2

bb2:                                              ; preds = %bb1, %start
  ret void

bb1:                                              ; preds = %start
; call __rustc::__rust_dealloc
  call void @_RNvCshXwFllX56pT_7___rustc14___rust_dealloc(ptr %ptr, i64 %layout.1, i64 %layout.0) #29
  br label %bb2
}

; <std::thread::lifecycle::spawn_unchecked::MaybeDangling<thread::main::{closure#0}> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXs_NvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedINtB4_13MaybeDanglingNCNvCs1ZQ7WksYxcw_6thread4main0ENtNtNtCslH02haMvknO_4core3ops4drop4Drop4dropB1p_(ptr align 8 %self) unnamed_addr #0 {
start:
; call core::ptr::drop_in_place::<thread::main::{closure#0}>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNCNvCs1ZQ7WksYxcw_6thread4main0EBK_(ptr align 8 %self)
  ret void
}

; <&mut std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write::write_fmt::SpecWriteFmt>::spec_write_fmt
; Function Attrs: inlinehint nonlazybind uwtable
define internal zeroext i1 @_RNvXs_NvNtNtCslH02haMvknO_4core3fmt5Write9write_fmtQINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtBV_3sys5stdio4unix6StderrENtB4_12SpecWriteFmt14spec_write_fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr %0, ptr %1) unnamed_addr #1 {
start:
  %_3 = alloca [16 x i8], align 8
  %_0 = alloca [1 x i8], align 1
  %args = alloca [16 x i8], align 8
  store ptr %0, ptr %args, align 8
  %2 = getelementptr inbounds i8, ptr %args, i64 8
  store ptr %1, ptr %2, align 8
; call <core::fmt::Arguments>::as_statically_known_str
  %3 = call { ptr, i64 } @_RNvMs4_NtCslH02haMvknO_4core3fmtNtB5_9Arguments23as_statically_known_strCs1ZQ7WksYxcw_6thread(ptr align 8 %args) #25
  %4 = extractvalue { ptr, i64 } %3, 0
  %5 = extractvalue { ptr, i64 } %3, 1
  store ptr %4, ptr %_3, align 8
  %6 = getelementptr inbounds i8, ptr %_3, i64 8
  store i64 %5, ptr %6, align 8
  %7 = load ptr, ptr %_3, align 8
  %8 = getelementptr inbounds i8, ptr %_3, i64 8
  %9 = load i64, ptr %8, align 8
  %10 = ptrtoint ptr %7 to i64
  %11 = icmp eq i64 %10, 0
  %_5 = select i1 %11, i64 0, i64 1
  %12 = trunc nuw i64 %_5 to i1
  br i1 %12, label %bb2, label %bb4

bb2:                                              ; preds = %start
  %s.0 = load ptr, ptr %_3, align 8
  %13 = getelementptr inbounds i8, ptr %_3, i64 8
  %s.1 = load i64, ptr %13, align 8
; call <std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write>::write_str
  %14 = call zeroext i1 @_RNvXNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmtINtB2_7AdapterNtNtNtNtB6_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write9write_strCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 1 %s.0, i64 %s.1)
  %15 = zext i1 %14 to i8
  store i8 %15, ptr %_0, align 1
  br label %bb6

bb4:                                              ; preds = %start
  %16 = load ptr, ptr %args, align 8
  %17 = getelementptr inbounds i8, ptr %args, i64 8
  %18 = load ptr, ptr %17, align 8
; call core::fmt::write
  %19 = call zeroext i1 @_ZN4core3fmt5write17h83ebb4d32483be9eE(ptr align 1 %self, ptr align 8 @vtable.0, ptr %16, ptr %18)
  %20 = zext i1 %19 to i8
  store i8 %20, ptr %_0, align 1
  br label %bb6

bb6:                                              ; preds = %bb4, %bb2
  %21 = load i8, ptr %_0, align 1
  %22 = trunc nuw i8 %21 to i1
  ret i1 %22

bb7:                                              ; No predecessors!
  unreachable
}

; <core::panic::unwind_safe::AssertUnwindSafe<std::thread::lifecycle::spawn_unchecked<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}> as core::ops::function::FnOnce<()>>::call_once
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsl_NtNtCslH02haMvknO_4core5panic11unwind_safeINtB5_16AssertUnwindSafeNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00EINtNtNtB9_3ops8function6FnOnceuE9call_onceB2e_(ptr align 8 %self) unnamed_addr #1 {
start:
  %_3 = alloca [40 x i8], align 8
  %_2 = alloca [0 x i8], align 1
  call void @llvm.memcpy.p0.p0.i64(ptr align 8 %_3, ptr align 8 %self, i64 40, i1 false)
; call std::thread::lifecycle::spawn_unchecked::<thread::main::{closure#0}, ()>::{closure#1}::{closure#0}
  call void @_RNCNCINvNtNtCs7dz5ZklJ0d7_3std6thread9lifecycle15spawn_uncheckedNCNvCs1ZQ7WksYxcw_6thread4main0uEs_00B14_(ptr align 8 %_3) #25
  ret void
}

; <core::panic::unwind_safe::AssertUnwindSafe<<std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0}> as core::ops::function::FnOnce<()>>::call_once
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvXsl_NtNtCslH02haMvknO_4core5panic11unwind_safeINtB5_16AssertUnwindSafeNCNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB1h_6PacketuENtNtNtB9_3ops4drop4Drop4drop0EINtNtB2e_8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #1 {
start:
  %_2 = alloca [0 x i8], align 1
; call <<std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0} as core::ops::function::FnOnce<()>>::call_once
  call void @_RNvYNCNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtBa_6PacketuENtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0INtNtB16_8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr align 8 %self) #25
  ret void
}

; <alloc::boxed::Box<dyn core::any::Any + core::marker::Send> as core::fmt::Debug>::fmt
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvXsn_NtCshQKOepsJxml_5alloc5boxedINtB5_3BoxDNtNtCslH02haMvknO_4core3any3AnyNtNtBM_6marker4SendEL_ENtNtBM_3fmt5Debug3fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 8 %f) unnamed_addr #0 {
start:
  %_5.0 = load ptr, ptr %self, align 8
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_5.1 = load ptr, ptr %0, align 8
; call <dyn core::any::Any+core::marker::Send as core::fmt::Debug>::fmt
  %_0 = call zeroext i1 @"_ZN82_$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$u20$as$u20$core..fmt..Debug$GT$3fmt17hc9704c29bb54181eE"(ptr align 1 %_5.0, ptr align 8 %_5.1, ptr align 8 %f)
  ret i1 %_0
}

; <alloc::vec::Vec<alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
define internal void @_RNvXso_NtCshQKOepsJxml_5alloc3vecINtB5_3VecINtNtB7_5boxed3BoxDINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuEp6OutputuNtNtB15_6marker4SendEL_EENtNtB13_4drop4Drop4dropCs1ZQ7WksYxcw_6thread(ptr align 8 %self) unnamed_addr #0 {
start:
  %0 = getelementptr inbounds i8, ptr %self, i64 8
  %_5 = load ptr, ptr %0, align 8
  %1 = getelementptr inbounds i8, ptr %self, i64 16
  %len = load i64, ptr %1, align 8
; call core::ptr::drop_in_place::<[alloc::boxed::Box<dyn core::ops::function::FnOnce<(), Output = ()> + core::marker::Send>]>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeSINtNtCshQKOepsJxml_5alloc5boxed3BoxDINtNtNtB4_3ops8function6FnOnceuEp6OutputuNtNtB4_6marker4SendEL_EECs1ZQ7WksYxcw_6thread(ptr align 8 %_5, i64 %len)
  ret void
}

; <fn() as core::ops::function::FnOnce<()>>::call_once
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvYFEuINtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr %_1) unnamed_addr #1 {
start:
  %_2 = alloca [0 x i8], align 1
  call void %_1()
  ret void
}

; <std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write>::write_char
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvYINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtB9_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write10write_charCs1ZQ7WksYxcw_6thread(ptr align 8 %self, i32 %c) unnamed_addr #0 {
start:
  %_6 = alloca [4 x i8], align 1
  call void @llvm.memset.p0.i64(ptr align 1 %_6, i8 0, i64 4, i1 false)
; call core::char::methods::encode_utf8_raw
  %0 = call { ptr, i64 } @_RNvNtNtCslH02haMvknO_4core4char7methods15encode_utf8_rawCs1ZQ7WksYxcw_6thread(i32 %c, ptr align 1 %_6, i64 4) #25
  %v.0 = extractvalue { ptr, i64 } %0, 0
  %v.1 = extractvalue { ptr, i64 } %0, 1
; call <std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write>::write_str
  %_0 = call zeroext i1 @_RNvXNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmtINtB2_7AdapterNtNtNtNtB6_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write9write_strCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr align 1 %v.0, i64 %v.1)
  ret i1 %_0
}

; <std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write>::write_fmt
; Function Attrs: nonlazybind uwtable
define internal zeroext i1 @_RNvYINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtB9_3sys5stdio4unix6StderrENtNtCslH02haMvknO_4core3fmt5Write9write_fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr %args.0, ptr %args.1) unnamed_addr #0 {
start:
; call <&mut std::io::default_write_fmt::Adapter<std::sys::stdio::unix::Stderr> as core::fmt::Write::write_fmt::SpecWriteFmt>::spec_write_fmt
  %_0 = call zeroext i1 @_RNvXs_NvNtNtCslH02haMvknO_4core3fmt5Write9write_fmtQINtNvNtCs7dz5ZklJ0d7_3std2io17default_write_fmt7AdapterNtNtNtNtBV_3sys5stdio4unix6StderrENtB4_12SpecWriteFmt14spec_write_fmtCs1ZQ7WksYxcw_6thread(ptr align 8 %self, ptr %args.0, ptr %args.1) #25
  ret i1 %_0
}

; <std::rt::lang_start<()>::{closure#0} as core::ops::function::FnOnce<()>>::call_once
; Function Attrs: inlinehint nonlazybind uwtable
define internal i32 @_RNvYNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0INtNtNtCslH02haMvknO_4core3ops8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %1 = alloca [16 x i8], align 8
  %_2 = alloca [0 x i8], align 1
  %_1 = alloca [8 x i8], align 8
  store ptr %0, ptr %_1, align 8
; invoke std::rt::lang_start::<()>::{closure#0}
  %_0 = invoke i32 @_RNCINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuE0Cs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb1 unwind label %cleanup

bb3:                                              ; preds = %cleanup
  %2 = load ptr, ptr %1, align 8
  %3 = getelementptr inbounds i8, ptr %1, i64 8
  %4 = load i32, ptr %3, align 8
  %5 = insertvalue { ptr, i32 } poison, ptr %2, 0
  %6 = insertvalue { ptr, i32 } %5, i32 %4, 1
  resume { ptr, i32 } %6

cleanup:                                          ; preds = %start
  %7 = landingpad { ptr, i32 }
          cleanup
  %8 = extractvalue { ptr, i32 } %7, 0
  %9 = extractvalue { ptr, i32 } %7, 1
  store ptr %8, ptr %1, align 8
  %10 = getelementptr inbounds i8, ptr %1, i64 8
  store i32 %9, ptr %10, align 8
  br label %bb3

bb1:                                              ; preds = %start
  ret i32 %_0
}

; <<std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0} as core::ops::function::FnOnce<()>>::call_once
; Function Attrs: inlinehint nonlazybind uwtable
define internal void @_RNvYNCNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtBa_6PacketuENtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0INtNtB16_8function6FnOnceuE9call_onceCs1ZQ7WksYxcw_6thread(ptr align 8 %0) unnamed_addr #1 personality ptr @rust_eh_personality {
start:
  %1 = alloca [16 x i8], align 8
  %_2 = alloca [0 x i8], align 1
  %_1 = alloca [8 x i8], align 8
  store ptr %0, ptr %_1, align 8
; invoke <std::thread::lifecycle::Packet<()> as core::ops::drop::Drop>::drop::{closure#0}
  invoke void @_RNCNvXs0_NtNtCs7dz5ZklJ0d7_3std6thread9lifecycleINtB7_6PacketuENtNtNtCslH02haMvknO_4core3ops4drop4Drop4drop0Cs1ZQ7WksYxcw_6thread(ptr align 8 %_1)
          to label %bb1 unwind label %cleanup

bb3:                                              ; preds = %cleanup
  %2 = load ptr, ptr %1, align 8
  %3 = getelementptr inbounds i8, ptr %1, i64 8
  %4 = load i32, ptr %3, align 8
  %5 = insertvalue { ptr, i32 } poison, ptr %2, 0
  %6 = insertvalue { ptr, i32 } %5, i32 %4, 1
  resume { ptr, i32 } %6

cleanup:                                          ; preds = %start
  %7 = landingpad { ptr, i32 }
          cleanup
  %8 = extractvalue { ptr, i32 } %7, 0
  %9 = extractvalue { ptr, i32 } %7, 1
  store ptr %8, ptr %1, align 8
  %10 = getelementptr inbounds i8, ptr %1, i64 8
  store i32 %9, ptr %10, align 8
  br label %bb3

bb1:                                              ; preds = %start
  ret void
}

; <std::sys::stdio::unix::Stderr as std::io::Write>::write_all
; Function Attrs: nonlazybind uwtable
define internal ptr @_RNvYNtNtNtNtCs7dz5ZklJ0d7_3std3sys5stdio4unix6StderrNtNtBa_2io5Write9write_allCs1ZQ7WksYxcw_6thread(ptr align 1 %self, ptr align 1 %0, i64 %1) unnamed_addr #0 personality ptr @rust_eh_personality {
start:
  %2 = alloca [16 x i8], align 8
  %_16 = alloca [16 x i8], align 8
  %_11 = alloca [1 x i8], align 1
  %_5 = alloca [16 x i8], align 8
  %_0 = alloca [8 x i8], align 8
  %buf = alloca [16 x i8], align 8
  store ptr %0, ptr %buf, align 8
  %3 = getelementptr inbounds i8, ptr %buf, i64 8
  store i64 %1, ptr %3, align 8
  br label %bb1

bb1:                                              ; preds = %bb15, %start
  %self.0 = load ptr, ptr %buf, align 8
  %4 = getelementptr inbounds i8, ptr %buf, i64 8
  %self.1 = load i64, ptr %4, align 8
  %_3 = icmp eq i64 %self.1, 0
  br i1 %_3, label %bb2, label %bb3

bb3:                                              ; preds = %bb1
  %_6.0 = load ptr, ptr %buf, align 8
  %5 = getelementptr inbounds i8, ptr %buf, i64 8
  %_6.1 = load i64, ptr %5, align 8
; call <std::sys::stdio::unix::Stderr as std::io::Write>::write
  %6 = call { i64, ptr } @"_ZN64_$LT$std..sys..stdio..unix..Stderr$u20$as$u20$std..io..Write$GT$5write17h4460de559b823060E"(ptr align 1 %self, ptr align 1 %_6.0, i64 %_6.1)
  %7 = extractvalue { i64, ptr } %6, 0
  %8 = extractvalue { i64, ptr } %6, 1
  store i64 %7, ptr %_5, align 8
  %9 = getelementptr inbounds i8, ptr %_5, i64 8
  store ptr %8, ptr %9, align 8
  %_7 = load i64, ptr %_5, align 8
  %10 = getelementptr inbounds i8, ptr %_5, i64 8
  %11 = load ptr, ptr %10, align 8
  %12 = trunc nuw i64 %_7 to i1
  br i1 %12, label %bb7, label %bb6

bb2:                                              ; preds = %bb1
  store ptr null, ptr %_0, align 8
  br label %bb13

bb7:                                              ; preds = %bb3
  %13 = getelementptr inbounds i8, ptr %_5, i64 8
  %_26 = load ptr, ptr %13, align 8
; invoke std::io::error::repr_bitpacked::decode_repr::<&std::io::error::Custom, <std::io::error::repr_bitpacked::Repr>::data::{closure#0}>
  invoke void @_RINvNtNtNtCs7dz5ZklJ0d7_3std2io5error14repr_bitpacked11decode_reprRNtB4_6CustomNCNvMs0_B2_NtB2_4Repr4data0ECs1ZQ7WksYxcw_6thread(ptr sret([16 x i8]) align 8 %_16, ptr %_26)
          to label %bb25 unwind label %cleanup

bb6:                                              ; preds = %bb3
  %14 = getelementptr inbounds i8, ptr %_5, i64 8
  %15 = load i64, ptr %14, align 8
  %16 = icmp eq i64 %15, 0
  br i1 %16, label %bb9, label %bb8

bb9:                                              ; preds = %bb6
  store ptr @alloc_0c6bd0c1dc63d8d7fb1eb0c800f5dec2, ptr %_0, align 8
  br label %bb12

bb8:                                              ; preds = %bb6
  %17 = getelementptr inbounds i8, ptr %_5, i64 8
  %n = load i64, ptr %17, align 8
  %18 = load ptr, ptr %buf, align 8
  %19 = getelementptr inbounds i8, ptr %buf, i64 8
  %_31 = load i64, ptr %19, align 8
  %_30 = icmp ugt i64 %n, %_31
  br i1 %_30, label %bb26, label %bb27

bb12:                                             ; preds = %bb11, %bb9
  br label %bb13

bb27:                                             ; preds = %bb8
  %new_len = sub nuw i64 %_31, %n
  %_35.0 = load ptr, ptr %buf, align 8
  %20 = getelementptr inbounds i8, ptr %buf, i64 8
  %_35.1 = load i64, ptr %20, align 8
  %_37 = getelementptr inbounds nuw i8, ptr %_35.0, i64 %n
  store ptr %_37, ptr %buf, align 8
  %21 = getelementptr inbounds i8, ptr %buf, i64 8
  store i64 %new_len, ptr %21, align 8
  br label %bb17

bb26:                                             ; preds = %bb8
; invoke core::slice::index::slice_index_fail
  invoke void @_ZN4core5slice5index16slice_index_fail17hbd24f17dd87e846dE(i64 %n, i64 %_31, i64 %_31, ptr align 8 @alloc_eedad3e078da48d32cde52574933c09c) #23
          to label %unreachable unwind label %cleanup

bb17:                                             ; preds = %bb10, %bb27
  %_13 = load i64, ptr %_5, align 8
  %22 = getelementptr inbounds i8, ptr %_5, i64 8
  %23 = load ptr, ptr %22, align 8
  %24 = trunc nuw i64 %_13 to i1
  br i1 %24, label %bb16, label %bb15

bb19:                                             ; preds = %cleanup
  %_14 = load i64, ptr %_5, align 8
  %25 = getelementptr inbounds i8, ptr %_5, i64 8
  %26 = load ptr, ptr %25, align 8
  %27 = icmp eq i64 %_14, 1
  br i1 %27, label %bb18, label %bb14

cleanup:                                          ; preds = %bb7, %bb26
  %28 = landingpad { ptr, i32 }
          cleanup
  %29 = extractvalue { ptr, i32 } %28, 0
  %30 = extractvalue { ptr, i32 } %28, 1
  store ptr %29, ptr %2, align 8
  %31 = getelementptr inbounds i8, ptr %2, i64 8
  store i32 %30, ptr %31, align 8
  br label %bb19

unreachable:                                      ; preds = %bb26
  unreachable

bb25:                                             ; preds = %bb7
  %32 = load i8, ptr %_16, align 8
  %_18 = zext i8 %32 to i64
  switch i64 %_18, label %bb5 [
    i64 0, label %bb23
    i64 1, label %bb21
    i64 2, label %bb20
    i64 3, label %bb22
  ]

bb5:                                              ; preds = %bb25
  unreachable

bb23:                                             ; preds = %bb25
  %33 = getelementptr inbounds i8, ptr %_16, i64 4
  %code = load i32, ptr %33, align 4
  %34 = icmp eq i32 %code, 4
  %35 = zext i1 %34 to i8
  store i8 %35, ptr %_11, align 1
  br label %bb24

bb21:                                             ; preds = %bb25
  %36 = getelementptr inbounds i8, ptr %_16, i64 1
  %kind = load i8, ptr %36, align 1
  %_28 = zext i8 %kind to i64
  %37 = icmp eq i64 %_28, 35
  %38 = zext i1 %37 to i8
  store i8 %38, ptr %_11, align 1
  br label %bb24

bb20:                                             ; preds = %bb25
  %39 = getelementptr inbounds i8, ptr %_16, i64 8
  %m = load ptr, ptr %39, align 8
  %40 = getelementptr inbounds i8, ptr %m, i64 16
  %41 = load i8, ptr %40, align 8
  %_27 = zext i8 %41 to i64
  %42 = icmp eq i64 %_27, 35
  %43 = zext i1 %42 to i8
  store i8 %43, ptr %_11, align 1
  br label %bb24

bb22:                                             ; preds = %bb25
  %44 = getelementptr inbounds i8, ptr %_16, i64 8
  %c = load ptr, ptr %44, align 8
  %45 = getelementptr inbounds i8, ptr %c, i64 16
  %46 = load i8, ptr %45, align 8
  %_29 = zext i8 %46 to i64
  %47 = icmp eq i64 %_29, 35
  %48 = zext i1 %47 to i8
  store i8 %48, ptr %_11, align 1
  br label %bb24

bb24:                                             ; preds = %bb22, %bb20, %bb21, %bb23
  %49 = load i8, ptr %_11, align 1
  %50 = trunc nuw i8 %49 to i1
  br i1 %50, label %bb10, label %bb11

bb11:                                             ; preds = %bb24
  %51 = getelementptr inbounds i8, ptr %_5, i64 8
  %e = load ptr, ptr %51, align 8
  store ptr %e, ptr %_0, align 8
  br label %bb12

bb10:                                             ; preds = %bb24
  br label %bb17

bb13:                                             ; preds = %bb2, %bb12
  %52 = load ptr, ptr %_0, align 8
  ret ptr %52

bb16:                                             ; preds = %bb17
  %53 = getelementptr inbounds i8, ptr %_5, i64 8
; call core::ptr::drop_in_place::<std::io::error::Error>
  call void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorECs1ZQ7WksYxcw_6thread(ptr align 8 %53)
  br label %bb15

bb15:                                             ; preds = %bb16, %bb17
  br label %bb1

bb18:                                             ; preds = %bb19
  %54 = getelementptr inbounds i8, ptr %_5, i64 8
; invoke core::ptr::drop_in_place::<std::io::error::Error>
  invoke void @_RINvNtCslH02haMvknO_4core3ptr13drop_in_placeNtNtNtCs7dz5ZklJ0d7_3std2io5error5ErrorECs1ZQ7WksYxcw_6thread(ptr align 8 %54) #22
          to label %bb14 unwind label %terminate

bb14:                                             ; preds = %bb18, %bb19
  %55 = load ptr, ptr %2, align 8
  %56 = getelementptr inbounds i8, ptr %2, i64 8
  %57 = load i32, ptr %56, align 8
  %58 = insertvalue { ptr, i32 } poison, ptr %55, 0
  %59 = insertvalue { ptr, i32 } %58, i32 %57, 1
  resume { ptr, i32 } %59

terminate:                                        ; preds = %bb18
  %60 = landingpad { ptr, i32 }
          filter [0 x ptr] zeroinitializer
; call core::panicking::panic_in_cleanup
  call void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() #24
  unreachable
}

; <std::sys::stdio::unix::Stderr as std::io::Write>::write_fmt
; Function Attrs: nonlazybind uwtable
define internal ptr @_RNvYNtNtNtNtCs7dz5ZklJ0d7_3std3sys5stdio4unix6StderrNtNtBa_2io5Write9write_fmtCs1ZQ7WksYxcw_6thread(ptr align 1 %self, ptr %0, ptr %1) unnamed_addr #0 {
start:
  %_3 = alloca [16 x i8], align 8
  %_0 = alloca [8 x i8], align 8
  %args = alloca [16 x i8], align 8
  store ptr %0, ptr %args, align 8
  %2 = getelementptr inbounds i8, ptr %args, i64 8
  store ptr %1, ptr %2, align 8
; call <core::fmt::Arguments>::as_statically_known_str
  %3 = call { ptr, i64 } @_RNvMs4_NtCslH02haMvknO_4core3fmtNtB5_9Arguments23as_statically_known_strCs1ZQ7WksYxcw_6thread(ptr align 8 %args) #25
  %4 = extractvalue { ptr, i64 } %3, 0
  %5 = extractvalue { ptr, i64 } %3, 1
  store ptr %4, ptr %_3, align 8
  %6 = getelementptr inbounds i8, ptr %_3, i64 8
  store i64 %5, ptr %6, align 8
  %7 = load ptr, ptr %_3, align 8
  %8 = getelementptr inbounds i8, ptr %_3, i64 8
  %9 = load i64, ptr %8, align 8
  %10 = ptrtoint ptr %7 to i64
  %11 = icmp eq i64 %10, 0
  %_5 = select i1 %11, i64 0, i64 1
  %12 = trunc nuw i64 %_5 to i1
  br i1 %12, label %bb2, label %bb4

bb2:                                              ; preds = %start
  %s.0 = load ptr, ptr %_3, align 8
  %13 = getelementptr inbounds i8, ptr %_3, i64 8
  %s.1 = load i64, ptr %13, align 8
; call <std::sys::stdio::unix::Stderr as std::io::Write>::write_all
  %14 = call ptr @_RNvYNtNtNtNtCs7dz5ZklJ0d7_3std3sys5stdio4unix6StderrNtNtBa_2io5Write9write_allCs1ZQ7WksYxcw_6thread(ptr align 1 %self, ptr align 1 %s.0, i64 %s.1)
  store ptr %14, ptr %_0, align 8
  br label %bb5

bb4:                                              ; preds = %start
  %15 = load ptr, ptr %args, align 8
  %16 = getelementptr inbounds i8, ptr %args, i64 8
  %17 = load ptr, ptr %16, align 8
; call std::io::default_write_fmt::<std::sys::stdio::unix::Stderr>
  %18 = call ptr @_RINvNtCs7dz5ZklJ0d7_3std2io17default_write_fmtNtNtNtNtB4_3sys5stdio4unix6StderrECs1ZQ7WksYxcw_6thread(ptr align 1 %self, ptr %15, ptr %17)
  store ptr %18, ptr %_0, align 8
  br label %bb5

bb5:                                              ; preds = %bb4, %bb2
  %19 = load ptr, ptr %_0, align 8
  ret ptr %19

bb6:                                              ; No predecessors!
  unreachable
}

; Function Attrs: nocallback nofree nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #6

; Function Attrs: nounwind nonlazybind uwtable
declare i32 @rust_eh_personality(i32, i32, i64, ptr, ptr) unnamed_addr #2

; core::fmt::write
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @_ZN4core3fmt5write17h83ebb4d32483be9eE(ptr align 1, ptr align 8, ptr, ptr) unnamed_addr #0

; core::panicking::panic_fmt
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core9panicking9panic_fmt17ha564519d657d9c46E(ptr, ptr, ptr align 8) unnamed_addr #7

; core::panicking::panic_in_cleanup
; Function Attrs: cold minsize noinline noreturn nounwind nonlazybind optsize uwtable
declare void @_ZN4core9panicking16panic_in_cleanup17hef8172a13b435994E() unnamed_addr #8

; std::rt::lang_start_internal
; Function Attrs: nonlazybind uwtable
declare i64 @_ZN3std2rt19lang_start_internal17h74b643a2cc7fe3b4E(ptr align 1, ptr align 8, i64, ptr, i8) unnamed_addr #0

; std::env::_var_os
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std3env7_var_os17hf92937d44c6b6240E(ptr sret([24 x i8]) align 8, ptr align 1, i64) unnamed_addr #0

; <alloc::vec::Vec<T,A> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
declare void @"_ZN70_$LT$alloc..vec..Vec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17haf58997aa264ba29E"(ptr align 8) unnamed_addr #0

; <alloc::raw_vec::RawVec<T,A> as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
declare void @"_ZN77_$LT$alloc..raw_vec..RawVec$LT$T$C$A$GT$$u20$as$u20$core..ops..drop..Drop$GT$4drop17hddb8cc8b3e3adb1fE"(ptr align 8) unnamed_addr #0

; <std::thread::spawnhook::SpawnHooks as core::ops::drop::Drop>::drop
; Function Attrs: nonlazybind uwtable
declare void @"_ZN76_$LT$std..thread..spawnhook..SpawnHooks$u20$as$u20$core..ops..drop..Drop$GT$4drop17h74e13c3635814221E"(ptr align 8) unnamed_addr #0

; std::thread::id::ThreadId::new
; Function Attrs: nonlazybind uwtable
declare i64 @_ZN3std6thread2id8ThreadId3new17h9634a079542904faE() unnamed_addr #0

; std::thread::thread::Thread::new
; Function Attrs: nonlazybind uwtable
declare ptr @_ZN3std6thread6thread6Thread3new17h41a8f2b84f36f158E(i64, ptr align 8) unnamed_addr #0

; std::thread::spawnhook::run_spawn_hooks
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread9spawnhook15run_spawn_hooks17h2fd4e9ea418bb515E(ptr sret([32 x i8]) align 8, ptr align 8) unnamed_addr #0

; std::thread::scoped::ScopeData::increment_num_running_threads
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread6scoped9ScopeData29increment_num_running_threads17hb57741cf3b964554E(ptr align 8) unnamed_addr #0

; std::sys::thread::unix::Thread::new
; Function Attrs: nonlazybind uwtable
declare { i64, ptr } @_ZN3std3sys6thread4unix6Thread3new17ha3f46d5ce101487fE(i64, ptr align 8) unnamed_addr #0

; Function Attrs: cold noreturn nounwind memory(inaccessiblemem: write)
declare void @llvm.trap() #9

; core::panicking::panic
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core9panicking5panic17h40aea00c5b72b770E(ptr align 1, i64, ptr align 8) unnamed_addr #7

; std::panicking::catch_unwind::cleanup
; Function Attrs: cold minsize nonlazybind optsize uwtable
declare { ptr, ptr } @_ZN3std9panicking12catch_unwind7cleanup17h555328e3add0da04E(ptr) unnamed_addr #10

; core::panicking::panic_cannot_unwind
; Function Attrs: cold minsize noinline noreturn nounwind nonlazybind optsize uwtable
declare void @_ZN4core9panicking19panic_cannot_unwind17h85c6e55646eb04d5E() unnamed_addr #8

; Function Attrs: nonlazybind
define internal i32 @__rust_try(ptr %0, ptr %1, ptr %2) unnamed_addr #11 personality ptr @rust_eh_personality {
entry-block:
  invoke void %0(ptr %1)
          to label %then unwind label %catch

then:                                             ; preds = %entry-block
  ret i32 0

catch:                                            ; preds = %entry-block
  %3 = landingpad { ptr, i32 }
          catch ptr null
  %4 = extractvalue { ptr, i32 } %3, 0
  call void %2(ptr %1, ptr %4)
  ret i32 1
}

; core::str::converts::from_utf8
; Function Attrs: nonlazybind uwtable
declare void @_ZN4core3str8converts9from_utf817hd4454ac14cbbb790E(ptr sret([24 x i8]) align 8, ptr align 1, i64) unnamed_addr #0

; std::thread::spawnhook::ChildSpawnHooks::run
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread9spawnhook15ChildSpawnHooks3run17hb3452cd8d94268eeE(ptr align 8) unnamed_addr #0

; std::io::stdio::_eprint
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std2io5stdio7_eprint17hbab4723ed852db00E(ptr, ptr) unnamed_addr #0

; __rustc::__rust_no_alloc_shim_is_unstable_v2
; Function Attrs: nounwind nonlazybind uwtable
declare void @_RNvCshXwFllX56pT_7___rustc35___rust_no_alloc_shim_is_unstable_v2() unnamed_addr #2

; __rustc::__rust_alloc
; Function Attrs: nounwind nonlazybind allockind("alloc,uninitialized,aligned") allocsize(0) uwtable
declare noalias ptr @_RNvCshXwFllX56pT_7___rustc12___rust_alloc(i64, i64 allocalign) unnamed_addr #12

; __rustc::__rust_alloc_zeroed
; Function Attrs: nounwind nonlazybind allockind("alloc,zeroed,aligned") allocsize(0) uwtable
declare noalias ptr @_RNvCshXwFllX56pT_7___rustc19___rust_alloc_zeroed(i64, i64 allocalign) unnamed_addr #13

; <std::io::error::Error as core::fmt::Debug>::fmt
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN58_$LT$std..io..error..Error$u20$as$u20$core..fmt..Debug$GT$3fmt17hc82eaafd95b21bb2E"(ptr align 8, ptr align 8) unnamed_addr #0

; core::result::unwrap_failed
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core6result13unwrap_failed17h23873bb39ca9a844E(ptr align 1, i64, ptr align 1, ptr align 8, ptr align 8) unnamed_addr #7

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare i64 @llvm.ctpop.i64(i64) #14

; std::sys::thread::unix::Thread::join
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std3sys6thread4unix6Thread4join17h374119ce8108eae3E(i64) unnamed_addr #0

; core::option::expect_failed
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core6option13expect_failed17haa427e232c7e13abE(ptr align 1, i64, ptr align 8) unnamed_addr #7

; core::option::unwrap_failed
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core6option13unwrap_failed17h496213fb77d124e0E(ptr align 8) unnamed_addr #7

; Function Attrs: convergent nocallback nofree nosync nounwind willreturn memory(none)
declare i1 @llvm.is.constant.i1(i1) #15

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare { i64, i1 } @llvm.umul.with.overflow.i64(i64, i64) #14

; core::num::from_ascii_radix_panic
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core3num22from_ascii_radix_panic17hf758b1b01e3e1163E(i32, ptr align 8) unnamed_addr #7

; alloc::alloc::handle_alloc_error
; Function Attrs: cold minsize noreturn nonlazybind optsize uwtable
declare void @_ZN5alloc5alloc18handle_alloc_error17h841640659ea7a4e7E(i64, i64) unnamed_addr #16

; core::char::methods::encode_utf8_raw::do_panic::runtime
; Function Attrs: noreturn nonlazybind uwtable
declare void @_ZN4core4char7methods15encode_utf8_raw8do_panic7runtime17h4a4a3f74cecdac32E(i32, i64, i64, ptr align 8) unnamed_addr #17

; core::alloc::layout::Layout::is_size_align_valid
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @_ZN4core5alloc6layout6Layout19is_size_align_valid17h9509355dc48d74e7E(i64, i64) unnamed_addr #0

; core::panicking::panic_nounwind_fmt
; Function Attrs: cold noinline noreturn nounwind nonlazybind uwtable
declare void @_ZN4core9panicking18panic_nounwind_fmt17h2987a0c8ccb716e5E(ptr, ptr, i1 zeroext, ptr align 8) unnamed_addr #18

; core::panicking::panic_const::panic_const_div_by_zero
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core9panicking11panic_const23panic_const_div_by_zero17h864c62c6828889b7E(ptr align 8) unnamed_addr #7

; std::process::abort
; Function Attrs: cold noreturn nonlazybind uwtable
declare void @_ZN3std7process5abort17hd6968eb6070d272fE() unnamed_addr #19

; std::thread::scoped::ScopeData::decrement_num_running_threads
; Function Attrs: nonlazybind uwtable
declare void @_ZN3std6thread6scoped9ScopeData29decrement_num_running_threads17hf2e179f39579bc04E(ptr align 8, i1 zeroext) unnamed_addr #0

; alloc::raw_vec::RawVecInner<A>::deallocate
; Function Attrs: nonlazybind uwtable
declare void @"_ZN5alloc7raw_vec20RawVecInner$LT$A$GT$10deallocate17hda49e5f4706e2450E"(ptr align 8, i64, i64) unnamed_addr #0

; alloc::sync::Arc<T,A>::drop_slow
; Function Attrs: noinline nonlazybind uwtable
declare void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h6cc47f6f4a66ff67E"(ptr align 8) unnamed_addr #3

; alloc::sync::Arc<T,A>::drop_slow
; Function Attrs: noinline nonlazybind uwtable
declare void @"_ZN5alloc4sync16Arc$LT$T$C$A$GT$9drop_slow17h574b32537543db1fE"(ptr align 8) unnamed_addr #3

; core::fmt::num::imp::<impl core::fmt::Display for i32>::fmt
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN4core3fmt3num3imp52_$LT$impl$u20$core..fmt..Display$u20$for$u20$i32$GT$3fmt17hf8230ed633873c22E"(ptr align 4, ptr align 8) unnamed_addr #0

; core::fmt::num::<impl core::fmt::UpperHex for i32>::fmt
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN4core3fmt3num53_$LT$impl$u20$core..fmt..UpperHex$u20$for$u20$i32$GT$3fmt17hbe824f8673384f38E"(ptr align 4, ptr align 8) unnamed_addr #0

; core::fmt::num::<impl core::fmt::LowerHex for i32>::fmt
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN4core3fmt3num53_$LT$impl$u20$core..fmt..LowerHex$u20$for$u20$i32$GT$3fmt17h7bb896793fa7324aE"(ptr align 4, ptr align 8) unnamed_addr #0

; __rustc::__rust_dealloc
; Function Attrs: nounwind nonlazybind allockind("free") uwtable
declare void @_RNvCshXwFllX56pT_7___rustc14___rust_dealloc(ptr allocptr, i64, i64) unnamed_addr #20

; <dyn core::any::Any+core::marker::Send as core::fmt::Debug>::fmt
; Function Attrs: nonlazybind uwtable
declare zeroext i1 @"_ZN82_$LT$dyn$u20$core..any..Any$u2b$core..marker..Send$u20$as$u20$core..fmt..Debug$GT$3fmt17hc9704c29bb54181eE"(ptr align 1, ptr align 8, ptr align 8) unnamed_addr #0

; Function Attrs: nocallback nofree nounwind willreturn memory(argmem: write)
declare void @llvm.memset.p0.i64(ptr writeonly captures(none), i8, i64, i1 immarg) #21

; <std::sys::stdio::unix::Stderr as std::io::Write>::write
; Function Attrs: nonlazybind uwtable
declare { i64, ptr } @"_ZN64_$LT$std..sys..stdio..unix..Stderr$u20$as$u20$std..io..Write$GT$5write17h4460de559b823060E"(ptr align 1, ptr align 1, i64) unnamed_addr #0

; core::slice::index::slice_index_fail
; Function Attrs: cold noinline noreturn nonlazybind uwtable
declare void @_ZN4core5slice5index16slice_index_fail17hbd24f17dd87e846dE(i64, i64, i64, ptr align 8) unnamed_addr #7

; Function Attrs: nonlazybind
define i32 @main(i32 %0, ptr %1) unnamed_addr #11 {
top:
  %2 = sext i32 %0 to i64
; call std::rt::lang_start::<()>
  %3 = call i64 @_RINvNtCs7dz5ZklJ0d7_3std2rt10lang_startuECs1ZQ7WksYxcw_6thread(ptr @_RNvCs1ZQ7WksYxcw_6thread4main, i64 %2, ptr %1, i8 0)
  %4 = trunc i64 %3 to i32
  ret i32 %4
}

attributes #0 = { nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #1 = { inlinehint nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #2 = { nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #3 = { noinline nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #4 = { inlinehint nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #5 = { cold nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #6 = { nocallback nofree nounwind willreturn memory(argmem: readwrite) }
attributes #7 = { cold noinline noreturn nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #8 = { cold minsize noinline noreturn nounwind nonlazybind optsize uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #9 = { cold noreturn nounwind memory(inaccessiblemem: write) }
attributes #10 = { cold minsize nonlazybind optsize uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #11 = { nonlazybind "target-cpu"="x86-64" }
attributes #12 = { nounwind nonlazybind allockind("alloc,uninitialized,aligned") allocsize(0) uwtable "alloc-family"="__rust_alloc" "alloc-variant-zeroed"="_RNvCshXwFllX56pT_7___rustc19___rust_alloc_zeroed" "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #13 = { nounwind nonlazybind allockind("alloc,zeroed,aligned") allocsize(0) uwtable "alloc-family"="__rust_alloc" "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #14 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #15 = { convergent nocallback nofree nosync nounwind willreturn memory(none) }
attributes #16 = { cold minsize noreturn nonlazybind optsize uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #17 = { noreturn nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #18 = { cold noinline noreturn nounwind nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #19 = { cold noreturn nonlazybind uwtable "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #20 = { nounwind nonlazybind allockind("free") uwtable "alloc-family"="__rust_alloc" "probe-stack"="inline-asm" "target-cpu"="x86-64" }
attributes #21 = { nocallback nofree nounwind willreturn memory(argmem: write) }
attributes #22 = { cold }
attributes #23 = { noreturn }
attributes #24 = { cold noreturn nounwind }
attributes #25 = { inlinehint }
attributes #26 = { inlinehint nounwind }
attributes #27 = { noinline noreturn }
attributes #28 = { noinline }
attributes #29 = { nounwind }
attributes #30 = { noinline noreturn nounwind }

!llvm.module.flags = !{!0, !1, !2}
!llvm.ident = !{!3}

!0 = !{i32 8, !"PIC Level", i32 2}
!1 = !{i32 7, !"PIE Level", i32 2}
!2 = !{i32 2, !"RtLibUseGOT", i32 1}
!3 = !{!"rustc version 1.93.0 (254b59607 2026-01-19)"}
!4 = !{}
!5 = !{i64 20118790755285452}
