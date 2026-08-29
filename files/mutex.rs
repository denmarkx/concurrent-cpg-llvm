use std::sync::Mutex;

fn main() {
	let m = Mutex::new(1234);
	{
		let mut guard = m.lock().unwrap();
		*guard = 4321;
	}
}