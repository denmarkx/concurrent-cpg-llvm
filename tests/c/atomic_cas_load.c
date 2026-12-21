#include <pthread.h>
#include <stdatomic.h>

atomic_int x;
atomic_int seen;

void *w(void *a) {
  int zero = 0;
  if (atomic_compare_exchange_strong(&x, &zero, 1)) 
    atomic_store(&seen, atomic_load(&x));
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, 0, w, 0);
  atomic_store(&x, 7);
  pthread_join(t, 0);
  return atomic_load(&seen);
}
