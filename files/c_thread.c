#include <pthread.h>

static int x = 0;

void* worker(void*) {
	x++;
	return NULL;
}

void* worker2(void*) {
	int y = x;
	return NULL;
}


int main() {
	pthread_t handle;
	pthread_t handle2;
	pthread_create(&handle, NULL, worker, NULL);
	pthread_join(handle, NULL);

	pthread_create(&handle2, NULL, worker2, NULL);
	return 0;
}
