#include <pthread.h>
#include <stdatomic.h>

atomic_int x;

void *worker(void *a) {
    int seen = atomic_load(&x);
    if (seen < 1)
        atomic_compare_exchange_strong(&x, &seen, seen + 1);
    return NULL;
}

int main() {
    pthread_t t1;
    pthread_t t2;
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    int n = atomic_load(&x);
    return 0;
}
