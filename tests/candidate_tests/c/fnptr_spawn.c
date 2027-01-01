#include <pthread.h>

int x = 0;
int y = 0;

void *wa(void *a) {
  x = 1;
  return NULL;
}

void *wb(void *a) {
  y = 1;
  return 0;
}

int main(int argc, char **argv) {
  // just to make it so llvm doesnt resolve this itself
  void *(*f)(void *) = argc > 1 ? wa : wb;
  pthread_t t;
  pthread_create(&t, NULL, f, NULL);
  x = 2;
  y = 2;
  return 0;
}
