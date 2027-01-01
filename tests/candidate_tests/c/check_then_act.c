#include <pthread.h>

int x = 0;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *a) {
  if (x == 0)
    x = 1;
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, NULL, worker, NULL);
  x = 2;
  pthread_join(t, NULL);
  return 0;
}

