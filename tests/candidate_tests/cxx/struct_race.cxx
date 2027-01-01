#include <thread>

struct Data {
    int x = 0;

    void update() {
        x++;
    }
};

Data data;

void worker() {
    data.update();
}

int main() {
    std::thread t(worker);
    data.x = 3;
    t.join();
    return 0;
}
