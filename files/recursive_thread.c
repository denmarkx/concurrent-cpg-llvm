#include <pthread.h>

int x = 0;

void *worker(void *data) {
    x = 1;

    pthread_t t;
    if (data)
        pthread_create(&t, NULL, worker, NULL);

    return NULL;
}

int main() {
    pthread_t t;
    pthread_create(&t, NULL, worker, (void*)1);
    return 0;
}
