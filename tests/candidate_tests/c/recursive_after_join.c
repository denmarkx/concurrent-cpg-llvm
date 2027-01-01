#include <pthread.h>

int x = 0;
void *w(void *a) {
  x = 1;
  return NULL;
}

void rec(int n) {
  x = n;
  if (n)
    rec(n - 1);
}

int main() {
  pthread_t t;
  pthread_create(&t, NULL, w, NULL);
  pthread_join(t, NULL);
  rec(3);
  return 0;
}
