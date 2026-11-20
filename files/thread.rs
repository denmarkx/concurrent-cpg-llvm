use std::thread;
use std::sync::Arc;

fn main() {
    let x = Arc::new(1);
	let thread = thread::spawn(|| {
        dbg!(x);
	});
	thread.join().unwrap();
}