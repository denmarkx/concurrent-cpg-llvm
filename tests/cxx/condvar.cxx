#include <condition_variable>
#include <mutex>
#include <thread>

std::mutex m;
std::condition_variable cv;
bool flag = false;
int data = 0;

void worker() {
    std::lock_guard<std::mutex> g(m);
    data = 1;
    flag = true;
    cv.notify_one();
}

int main() {
    std::thread t(worker);
    int v;
    {
        std::unique_lock<std::mutex> l(m);
        cv.wait(l, [] {
            return flag;
        });
        v = data;
    }
    t.join();
    return v;
}
