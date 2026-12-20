#include <pthread.h>

int x = 0;
int calls = 0;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void take(void) {
  calls++;
  pthread_mutex_lock(&m);
}

void *w(void *a) {
  take();
  x++;
  pthread_mutex_unlock(&m);
  return NULL;
}

int main() {
  pthread_t t;
  pthread_create(&t, NULL, w, NULL);
  pthread_mutex_lock(&m);
  x = 2;
  pthread_mutex_unlock(&m);
  pthread_join(t, NULL);
  return 0;
}
