#include <pthread.h>

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

int x = 0;

void* worker(void*) {
    if (pthread_mutex_trylock(&m) == 0) {
        x++;
        pthread_mutex_unlock(&m);
    }

    return NULL;
}

int main(void) {
    pthread_t t;
    pthread_create(&t, NULL, worker, NULL);

    pthread_mutex_lock(&m);
    x = 5;
    pthread_mutex_unlock(&m);

    return 0;
}
