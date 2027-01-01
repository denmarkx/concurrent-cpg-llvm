#include <pthread.h>

int x = 0;
pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m2 = PTHREAD_MUTEX_INITIALIZER;

void *w1(void *a) {
  pthread_mutex_lock(&m1);
  x = 1;
  pthread_mutex_unlock(&m1);
  return NULL;
}

void *w2(void *a) {
  pthread_mutex_lock(&m2);
  x = 2;
  pthread_mutex_unlock(&m2);
  return NULL;
}

int main(void) {
  pthread_t a, b;
  pthread_create(&a, NULL, w1, NULL);
  pthread_create(&b, NULL, w2, NULL);
  return 0;
}
