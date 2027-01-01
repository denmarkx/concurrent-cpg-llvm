#include <atomic>
#include <thread>

std::atomic<int> flag;
int data = 0;

void worker() {
    data = 1;
    flag.store(1, std::memory_order_release);
}

int main() {
    std::thread t(worker);
    while (flag.load(std::memory_order_acquire) != 1) {}
    int v = data;
    t.join();
    return v;
}
