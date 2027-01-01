#include <pthread.h>

int x = 0;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *w(void *a) {
  pthread_mutex_lock(&m);
  if (x == 0)
    x = 1;
  pthread_mutex_unlock(&m);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, NULL, w, NULL);
  pthread_mutex_lock(&m);
  x = 2;
  pthread_mutex_unlock(&m);
  pthread_join(t, NULL);
  return 0;
}
