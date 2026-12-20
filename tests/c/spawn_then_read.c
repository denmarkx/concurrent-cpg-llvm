#include <pthread.h>
int x = 0;

void *w(void *a) {
  x = 1;
  return NULL;
}

int main(void) {
  pthread_t a;
  pthread_create(&a, NULL, w, NULL);

  int r = x;
  pthread_join(a, NULL);
  return r;
}
