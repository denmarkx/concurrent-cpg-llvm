#include <pthread.h>

int x = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void inc() {
  x++;
}

void *w(void *a) {
  pthread_mutex_lock(&m);
  inc();
  pthread_mutex_unlock(&m);
  return NULL;
}

int main() {
  pthread_t a;
  pthread_create(&a, NULL, w, NULL);
  pthread_mutex_lock(&m);
  x = 5;
  pthread_mutex_unlock(&m);
  pthread_join(a, NULL);
  return 0;
}
