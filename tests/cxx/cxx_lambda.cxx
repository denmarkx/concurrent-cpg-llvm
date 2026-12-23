#include <thread>

int x = 0;

int main() {
    std::thread t([] {
        x = 1;
    });
    x = 2;
    t.join();
    x = 3;
    return 0;
}