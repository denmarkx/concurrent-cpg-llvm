#include <thread>

int x = 0;

void worker() {
    x++;
}

int main() {
    std::thread t(worker);
    x = 1;
    t.join();
    return x;    
}
