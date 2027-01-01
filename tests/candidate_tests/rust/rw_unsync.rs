use std::sync::RwLock;
use std::thread;

static L : RwLock<()> = RwLock::new(());
static mut X : i32 = 0;

fn reader() {
    let _g = L.read().unwrap();
    // read is shared, so the write to X is not mutually exclusive
    unsafe { X = 1; }
}

fn main() {
    let t1 = thread::spawn(reader);
    let t2 = thread::spawn(reader);
    {
        // this, however, is fine because we explicitly have a write lock..
        let _g = L.write().unwrap();
        unsafe { X = 2; }
    }
    t1.join().unwrap();
    t2.join().unwrap();
}