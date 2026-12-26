#include <pthread.h>

static int x = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static int f(int n) {
    return n - 1;
}

void* worker(void*) {
    pthread_mutex_lock(&lock);
    int l = x;
    pthread_mutex_unlock(&lock);
    l = l + 1 - f(l);
    pthread_mutex_lock(&lock);
    x = l;
    pthread_mutex_unlock(&lock);
    return NULL;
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
