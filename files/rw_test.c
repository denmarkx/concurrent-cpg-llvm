#include <pthread.h>

pthread_rwlock_t rw = PTHREAD_RWLOCK_INITIALIZER;
int x = 0;

void *worker(void *data) {
    pthread_rwlock_rdlock(&rw);
    x++;
    pthread_rwlock_unlock(&rw);
    return 0;
}

int main() {
    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}