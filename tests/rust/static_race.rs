use std::thread;

static mut x : i32 = 0;

fn main() {
    let t = thread::spawn(|| {
        unsafe {
            x = 1;
        }
    });
    unsafe { x = 2; }
    t.join().unwrap();
    unsafe { x = 3; }
}
