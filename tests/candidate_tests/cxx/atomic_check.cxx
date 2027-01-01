#include <atomic>
#include <thread>

std::atomic<int> data{0};

void worker() {
    if (data.load() == 0)
        data.store(1);
}

int main() {
    std::thread t(worker);
    // it's possible, on some execution, for main to store between the
    // worker's load and store.
    data.store(2);
    t.join();
    return 0;
}
