#include <pthread.h>

static int x = 0;
pthread_mutex_t lock;

void* worker(void*) {
	pthread_mutex_lock(&lock);
	x++;
	pthread_mutex_unlock(&lock);
	return NULL;
}

void* worker2(void*) {
	pthread_mutex_lock(&lock);
	int y = x;
	pthread_mutex_unlock(&lock);
	return NULL;
}


int main() {
	pthread_t handle;
	pthread_t handle2;
	pthread_create(&handle, NULL, worker, NULL);
	// pthread_join(handle, NULL);

	pthread_create(&handle2, NULL, worker2, NULL);
	return 0;
}
