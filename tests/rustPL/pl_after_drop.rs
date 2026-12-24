use parking_lot::Mutex;
use std::thread;

static M : Mutex<()> = Mutex::new(());
static mut x: i32 = 0;

fn main() {
    let t = thread::spawn(|| {
        let g = M.lock();
        drop(g);
        unsafe { x = 1; }
    });
    {
        let _g = M.lock();
        unsafe { x = 2; }
    }
    t.join().unwrap();
}
