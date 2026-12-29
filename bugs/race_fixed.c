#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 20

long accum = 0;
pthread_mutex_t accum_mutex = PTHREAD_MUTEX_INITIALIZER;

void *square(void *param) {
    int x = *(int *)param;
    pthread_mutex_lock(&accum_mutex);
    accum += x * x;
    pthread_mutex_unlock(&accum_mutex);
    return NULL;
}

int main(void) {
    pthread_t threads[NUM_THREADS];
    int params[NUM_THREADS];
    for (int t = 0; t < NUM_THREADS; t++) {
        params[t] = t + 1;
        pthread_create(&threads[t], NULL, square, &params[t]);
    }
    for (int t = 0; t < NUM_THREADS; t++) pthread_join(threads[t], NULL);
    printf("%ld\n", accum);
    return 0;
}
