#include <pthread.h>

int x = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void rel(int n) {
  if (n)
    rel(n - 1);
  else
    pthread_mutex_unlock(&m);
}

void *w(void *a) {
  pthread_mutex_lock(&m);
  rel(1);
  x = 1;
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
