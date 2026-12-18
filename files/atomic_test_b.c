#include <pthread.h>
#include <stdatomic.h>

atomic_int data;

void *worker(void *a) {
    int t = atomic_load(&data);
    atomic_store(&data, t + 1);
    return NULL;
}

int main(void) {
    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    int x = atomic_load(&data);
    return 0;
}
