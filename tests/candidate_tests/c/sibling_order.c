#include <pthread.h>
int x = 0;

void *w1(void *a) {
  x = 1;
  return NULL;
}

void *w2(void *a) {
  return (void *)(long)x;
}

int main(void) {
  pthread_t a, b;
  pthread_create(&a, NULL, w1, NULL);
  pthread_join(a, NULL);

  pthread_create(&b, NULL, w2, NULL);
  pthread_join(b, NULL);
  return 0;
}
