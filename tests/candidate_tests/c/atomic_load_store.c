#include <pthread.h>
#include <stdatomic.h>

atomic_int owner;

void *w(void *a) {
  if (atomic_load(&owner) == 0)
    atomic_store(&owner, 1);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, 0, w, 0);
  atomic_store(&owner, 2);
  pthread_join(t, 0);
  return 0;
}
