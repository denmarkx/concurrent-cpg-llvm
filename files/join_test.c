#include <pthread.h>

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
int x = 0;

void *worker(void*) {
    pthread_mutex_lock(&m);
    x += 1;
    pthread_mutex_unlock(&m);
    return 0;
}

int main() {
    pthread_t arr[4];
    for (int i=0; i < 4; i++)
        pthread_create(&arr[i], NULL, worker, NULL);
    for (int i=0; i < 4; i++)
        pthread_join(arr[i], NULL);
    return x;
}
