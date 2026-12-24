static mut x : i64 = 0;

#[no_mangle]
pub extern "C" fn worker(_x: *mut u8) -> *mut u8 {
    unsafe { x+=1; }
    std::ptr::null_mut()
}
