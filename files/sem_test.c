#include <pthread.h>
#include <semaphore.h>

sem_t s;
int x = 0;

void *worker(void *data) {
    x = 1;
    sem_post(&s);
    return 0;
}

int main() {
    pthread_t t1;
    pthread_t t2;

    sem_init(&s, 0, 0);
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    sem_wait(&s);

    int v = x;

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return v;
}