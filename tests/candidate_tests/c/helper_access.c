#include <pthread.h>

int x = 0;

void inc() {
  x++;
}

void *w(void *a) {
  inc();
  return 0;
}

int main() {
  pthread_t a;
  pthread_create(&a, NULL, w, NULL);
  x = 5;
  pthread_join(a, NULL);
  return 0;
}
