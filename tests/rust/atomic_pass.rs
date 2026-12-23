use std::sync::atomic::{AtomicBool, Ordering};
use std::thread;

static FLAG : AtomicBool = AtomicBool::new(false);
static mut X : i32 = 0;

fn main() {
    let t = thread::spawn(|| {
        unsafe { X = 1; }
        FLAG.store(true, Ordering::Release);
    });

    while (!FLAG.load(Ordering::Acquire)) {}
    let _v = unsafe { X };
    t.join().unwrap();
}