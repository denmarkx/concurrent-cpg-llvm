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
  pthread_t t;
  pthread_create(&t, NULL, w, NULL);
  int f = atomic_load_explicit(&flag, memory_order_acquire);
  int d = data;
  return f == 1 ? d : 0;
}

