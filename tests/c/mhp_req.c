#include <pthread.h>
int x = 0;
int y = 0;

void *worker(void *a) {
  y = 1;
  return NULL;
}

int main(void) {
  pthread_t t;
  pthread_create(&t, NULL, worker, NULL);
  for (int i = 0; i < 4; i++)
    x = x + i;
  return 0;
}
