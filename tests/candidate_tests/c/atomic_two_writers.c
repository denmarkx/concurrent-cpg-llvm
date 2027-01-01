#include <pthread.h>
#include <stdatomic.h>

int data;
atomic_int flag;

void *w(void *a) {
  data = 1;
  atomic_store_explicit(&flag, 1, memory_order_release);
  return NULL;
}

int main() {
  pthread_t t, u;
  pthread_create(&t, NULL, w, NULL);
  pthread_create(&u, NULL, w, NULL);
  if (atomic_load_explicit(&flag, memory_order_acquire) == 1)
    return data;
  return 0;
}
