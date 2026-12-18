#include <pthread.h>
#include <stdatomic.h>

int data = 0;
atomic_int ready;

void *worker(void *a) {
    data = 100;
    atomic_store_explicit(&ready, 1, memory_order_relaxed);
    return NULL;
}

int main(void) {
    pthread_t t;
    pthread_create(&t, NULL, worker, NULL);

    if (atomic_load_explicit(&ready, memory_order_acquire) == 1)
        return data;
    return 0;
}
