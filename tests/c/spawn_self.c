#include <pthread.h>
int x = 0;

void *worker(void *a) {
  x = 1;
  pthread_t t;

  if (a)
    pthread_create(&t, NULL, worker, NULL);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, NULL, worker, (void *)1);
  return 0;
}
