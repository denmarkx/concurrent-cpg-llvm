#include <pthread.h>

int x = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void lock_w(pthread_mutex_t *p) { 
  pthread_mutex_lock(p);
}

void unlock_w(pthread_mutex_t *p) {
  pthread_mutex_unlock(p);
}

void *w(void *a) {
  lock_w(&m);
  x++;
  unlock_w(&m);
  return NULL;
}

int main(void) {
  pthread_t a, b;
  pthread_create(&a, NULL, w, NULL);
  pthread_create(&b, NULL, w, NULL);
  return 0;
}
