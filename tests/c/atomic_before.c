#include <pthread.h>
#include <stdatomic.h>

atomic_int x, y;
int r1, r2;

void *w(void *a) {
  atomic_store(&x, 1);
  r1 = atomic_load(&y);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, 0, w, 0);
  atomic_store(&y, 1);
  
  r2 = atomic_load(&x);
  pthread_join(t, 0);
  return r1 + r2;
}
