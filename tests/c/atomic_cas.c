#include <pthread.h>
#include <stdatomic.h>

atomic_int owner;

void *w(void *a) {
  int zero = 0;
  atomic_compare_exchange_strong(&owner, &zero, 1);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, 0, w, 0);
  atomic_store(&owner, 2);
  pthread_join(t, 0);
  return 0;
}
