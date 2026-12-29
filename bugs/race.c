/* This program has a data race on purpose. Helgrind finds it: make helgrind */
#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 20

long accum = 0;

void *square(void *param) {
    int x = *(int *)param;
    accum += x * x; /* a read and a write, which another thread can enter between */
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
