use parking_lot::Mutex;
use std::thread;

static M : Mutex<i32> = Mutex::new(0);

fn main() {
    let t = thread::spawn(|| {
        *M.lock() += 1;
    });
    *M.lock() += 1;
    t.join().unwrap();
}
