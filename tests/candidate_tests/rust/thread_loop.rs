use std::thread;

static mut X : i32 = 0;

fn main() {
    let mut handles = Vec::new();

    // still 2 races despite 4 threads
    // because the race itself is just a load/store and store/store.
    for _ in 0..4 {
        handles.push(thread::spawn(|| unsafe {
            X += 1;
        }));
    }

    for h in handles {
        h.join().unwrap();
    }
}
