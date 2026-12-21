#include <pthread.h>

pthread_barrier_t b;
int x = 0;

void *worker(void *data) {
    for (int i=0; i < 3; i++) {
        if (data)
            x = i;
        pthread_barrier_wait(&b);
        (void)(x);
    }
    return NULL;
}

int main() {
    pthread_t t1;
    pthread_t t2;

    pthread_barrier_init(&b, 0, 2);
    pthread_create(&t1, NULL, worker, (void*)1);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}