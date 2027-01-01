#include <pthread.h>
#include <stdatomic.h>

atomic_int counter;

void *w(void *a) {
  int t = atomic_load(&counter);
  atomic_store(&counter, t + 1);
  return NULL;
}

int main() {
  pthread_t a, b;
  pthread_create(&a, 0, w, 0);
  pthread_create(&b, 0, w, 0);
  pthread_join(a, 0);
  pthread_join(b, 0);
  return atomic_load(&counter);
}
