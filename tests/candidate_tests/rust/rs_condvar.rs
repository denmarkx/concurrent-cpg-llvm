use std::sync::{Condvar, Mutex};
use std::thread;

static M: Mutex<bool> = Mutex::new(false);
static CV : Condvar = Condvar::new();
static mut X : i32 = 0;

fn main() {
    let t = thread::spawn(|| {
        let mut g = M.lock().unwrap();
        unsafe { X = 1; }
        *g = true;
        CV.notify_one();
    });

    let mut g = M.lock().unwrap();
    while (!*g) {
        g = CV.wait(g).unwrap();
    }

    let _v = unsafe { X };
    drop(g);

    t.join().unwrap();
}
