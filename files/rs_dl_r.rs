use std::sync::Mutex;
use std::thread;

static A : Mutex<i32> = Mutex::new(0);

#[inline(never)]
fn wrapper() {
    *A.lock().unwrap() += 1;
}

fn main() {
    let t = thread::spawn(|| {
        let _a = A.lock().unwrap();
        wrapper();
    });

    t.join().unwrap();
}
