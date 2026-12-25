#include <pthread.h>

pthread_mutex_t a = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t b = PTHREAD_RECURSIVE_MUTEX_INITIALIZER;

int main() {
    pthread_mutex_lock(&a);
    pthread_mutex_lock(&a);
    pthread_mutex_lock(&b);
    pthread_mutex_lock(&b);
    return 0;
}
