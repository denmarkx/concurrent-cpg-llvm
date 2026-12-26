use std::sync::Mutex;
use std::thread;

static A : Mutex<i32> = Mutex::new(0);
static B : Mutex<i32> = Mutex::new(0);

fn main() {
    let t1 = thread::spawn(|| {
        let _a = A.lock().unwrap();
        let mut b = B.lock().unwrap();
        *b += 1;
    });

    let t2 = thread::spawn(|| {
        let _b = B.lock().unwrap();
        let mut a = A.lock().unwrap();
        *a += 1;
    });

    t1.join().unwrap();
    t2.join().unwrap();
}
