#include <pthread.h>
#include <stdatomic.h>

int data;
atomic_int flag;

void *w(void *a) {
  data = 1;
  atomic_signal_fence(memory_order_release);
  atomic_store_explicit(&flag, 1, memory_order_relaxed);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, NULL, w, NULL);
  
  if (atomic_load_explicit(&flag, memory_order_relaxed) == 1) {
    atomic_signal_fence(memory_order_acquire);
    return data;
  }

  return 0;
}
