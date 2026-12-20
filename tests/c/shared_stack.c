#include <pthread.h>

void *w(void *a) {
  *(int *)a = 1;
  return NULL;
}

int main() {
  int v = 0;
  int local = 0;
  pthread_t t;
  pthread_create(&t, NULL, w, &v);

  v = 2;
  local = 3;
  pthread_join(t, NULL);
  return v + local;
}
