#include <pthread.h>
#include <stdatomic.h>

atomic_int count;

void *w(void *a) {
  int seen = atomic_load(&count);
  if (seen < 1)
    atomic_compare_exchange_strong(&count, &seen, seen + 1);
  return 0;
}

int main() {
  pthread_t a, b;
  pthread_create(&a, 0, w, 0);
  pthread_create(&b, 0, w, 0);
  pthread_join(a, 0);
  pthread_join(b, 0);
  return atomic_load(&count);
}
