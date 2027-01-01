use std::sync::Once;
use std::thread;

static INIT : Once = Once::new();
static mut X : i32 = 0;

fn worker() -> i32 {
    INIT.call_once(||
        unsafe {
            X = 1;
        }
    );
    unsafe { X }
}

fn main() {
    let t1 = thread::spawn(worker);
    let t2 = thread::spawn(worker);
    t1.join().unwrap();
    t2.join().unwrap();
}
