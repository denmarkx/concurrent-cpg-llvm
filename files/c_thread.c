#include <pthread.h>

void* worker(void*) {
	return NULL;
}

int main() {
	pthread_t* handle;
	pthread_create(handle, NULL, worker, NULL);
	return 0;
}