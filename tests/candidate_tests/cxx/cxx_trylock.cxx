#include <mutex>
#include <thread>

std::mutex m;
int data = 0;

void worker() {
    if (m.try_lock()) {
        data++;
        m.unlock();
    }
}

int main() {
    std::thread t1(worker);
    std::thread t2(worker);
    t1.join();
    t2.join();
    return 0;
}
