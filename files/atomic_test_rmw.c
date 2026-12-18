#include <pthread.h>
#include <stdatomic.h>

atomic_int data;

void *w(void *a) {
    if (atomic_load(&data) < 1)
        atomic_fetch_add(&data, 1);
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, w, NULL);
    pthread_create(&t2, NULL, w, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    int x = atomic_load(&data);
    return 0;
}
