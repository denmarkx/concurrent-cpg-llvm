#include <pthread.h>
int x = 0;

void *w(void *a) {
  int t = x;
  x = t + 1;
  return 0;
}

int main() {
  pthread_t a, b;
  pthread_create(&a, NULL, w, NULL);
  pthread_create(&b, NULL, w, NULL);
  pthread_join(a, NULL);
  pthread_join(b, NULL);
  return x;
}
