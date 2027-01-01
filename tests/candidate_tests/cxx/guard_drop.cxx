#include <mutex>
#include <thread>

std::mutex m;
int data = 0;

void worker() {
    {
        std::lock_guard<std::mutex> g(m);
        data = 1;
    }
    data++;
}

int main() {
    std::thread t(worker);
    {
        std::lock_guard<std::mutex> g(m);
        data = 2;
    }
    t.join();
    return data;
}
