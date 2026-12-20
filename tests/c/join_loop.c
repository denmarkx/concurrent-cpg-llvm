#include <pthread.h>

int x = 0;

void *w(void *a) {
  x = 1;
  return NULL;
}

int main() {
  pthread_t t[4];
  for (int i = 0; i < 4; i++)
    pthread_create(&t[i], NULL, w, NULL);
  for (int i = 0; i < 4; i++)
    pthread_join(t[i], NULL);
  x = 2;
  return 0;
}
