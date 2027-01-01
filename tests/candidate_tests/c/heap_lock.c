#include <pthread.h>
#include <stdlib.h>

int x = 0;

void *w(void *a) {
  pthread_mutex_t *m = a;
  pthread_mutex_lock(m);
  x++;
  pthread_mutex_unlock(m);
  return NULL;
}

int main() {
  pthread_t t[2];
  for (int i = 0; i < 2; i++) {
    pthread_mutex_t *m = malloc(sizeof *m);
    pthread_mutex_init(m, NULL);
    pthread_create(&t[i], NULL, w, m);
  }
  return 0;
}
