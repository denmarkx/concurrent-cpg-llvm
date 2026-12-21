#include <pthread.h>

pthread_once_t once = PTHREAD_ONCE_INIT;
int x = 0;

void init() {
    x = 1;
}

void *worker(void *data) {
    pthread_once(&once, init);
    return (void*)(long)x;
}

// void *viewer(void *data) {
//     return (void*)(long)(x);
// }

int main() {
    pthread_t t1;
    pthread_t t2;
    // pthread_t t3;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    // pthread_create(&t3, NULL, viewer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    // pthread_join(t3, NULL);
    return 0;
}