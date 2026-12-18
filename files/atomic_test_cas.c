#include <pthread.h>
#include <stdatomic.h>

atomic_int x;
atomic_int seen;

void *worker(void *a) {
    int zero = 0;
    if (atomic_compare_exchange_strong(&x, &zero, 1))
      atomic_store(&seen, atomic_load(&x));
    return NULL;
}

int main(void) {
    pthread_t t;
    pthread_create(&t, NULL, worker, NULL);
    atomic_store(&x, 5);
    pthread_join(t, NULL);
    int x = atomic_load(&seen);
    return 0;
}
