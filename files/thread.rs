use std::thread;

fn main() {
	let thread = thread::spawn(|| {

	});
	thread.join().unwrap();
}