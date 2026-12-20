#include <pthread.h>
int x = 0;

void *w(void *a) {
  x = 1;
  return NULL;
}

int main() {
  pthread_t a;
  pthread_create(&a, NULL, w, NULL);
  pthread_join(a, NULL);
  x = 2;
  return 0;
}
