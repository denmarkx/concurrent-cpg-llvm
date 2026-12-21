#include <pthread.h>
#include <stdatomic.h>

int data;
atomic_int ready;

void *worker(void *a) {
  data = 2;
  atomic_store_explicit(&ready, 1, memory_order_relaxed);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, 0, worker, 0);
  if (atomic_load_explicit(&ready, memory_order_acquire) == 1)
    return data;
  return 0;
}

