use std::thread;
use std::sync::{Mutex, Arc};

struct P(*const i32);
unsafe impl Send for P {}

fn main() {
    let arc = Arc::new(Mutex::new(0));

    let ptr = {
        let g = arc.lock().unwrap();
        P(&*g as *const i32)
    };

    let arc2 = Arc::clone(&arc);

    let t = thread::spawn(move || {
        *arc2.lock().unwrap() += 1;
    });

    let _v = unsafe { *ptr.0 };
    t.join().unwrap();
}
