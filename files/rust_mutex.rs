use std::thread;
use std::sync::Mutex;

static m: Mutex<()> = Mutex::new(());
static mut x : i32 = 0;

fn main() {
    let t = thread::spawn(|| {
        let mut g = m.lock().unwrap();
        unsafe { x += 1; }
    });
    unsafe { x += 1; }
    t.join().unwrap();
}
