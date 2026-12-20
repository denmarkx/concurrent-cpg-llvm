#include <pthread.h>

int x = 0;
int y = 0;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void lock_w(pthread_mutex_t *p) {
    pthread_mutex_lock(p);
}

void unlock_w(pthread_mutex_t *p) {
    pthread_mutex_unlock(p);
}

void* worker(void*) {
    lock_w(&m);
    x++;
    unlock_w(&m);
    y = 1;
    return NULL;
}

int main(void) {
    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
