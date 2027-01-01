#include <mutex>
#include <thread>

std::once_flag flag;
int data = 0;

void worker() {
    std::call_once(flag, [] {
        data = 1;
    });
    (void)data;
}

int main() {
    std::thread t1(worker);
    std::thread t2(worker);
    t1.join();
    t2.join();
    return 0;
}
