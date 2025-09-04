#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define THINKING 0
#define HUNGRY 1
#define EATING 2

int *state;
pthread_mutex_t *mutex;
pthread_cond_t *cond;
int num_philosophers;
int max_eats;

void test(int i) {
    int left = (i + num_philosophers - 1) % num_philosophers;
    int right = (i + 1) % num_philosophers;
    if (state[i] == HUNGRY && state[left] != EATING && state[right] != EATING) {
        state[i] = EATING;
        printf("Philosopher %d is eating.\n", i + 1);
        pthread_cond_signal(&cond[i]);
    }
}

void take_forks(int i) {
    pthread_mutex_lock(&mutex[i]);
    state[i] = HUNGRY;
    printf("Philosopher %d is hungry.\n", i + 1);
    test(i);
    while (state[i] != EATING) {
        pthread_cond_wait(&cond[i], &mutex[i]);
    }
    pthread_mutex_unlock(&mutex[i]);
}

void put_forks(int i) {
    pthread_mutex_lock(&mutex[i]);
    state[i] = THINKING;
    printf("Philosopher %d is thinking.\n", i + 1);
    int left = (i + num_philosophers - 1) % num_philosophers;
    int right = (i + 1) % num_philosophers;
    test(left);
    test(right);
    pthread_mutex_unlock(&mutex[i]);
}

void* philosopher(void* num) {
    int i = *((int*)num);
    free(num);

    for (int eat_count = 0; eat_count < max_eats; eat_count++) {
        sleep(rand() % 3 + 1);  // Thinking
        take_forks(i);          // Hungry -> Eat
        sleep(rand() % 3 + 1);  // Eating
        put_forks(i);           // Finished eating -> Thinking
    }

    return NULL;
}

int main() {
    printf("Enter the number of philosophers: ");
    scanf("%d", &num_philosophers);
    printf("Enter the number of times each philosopher can eat: ");
    scanf("%d", &max_eats);

    state = (int*)malloc(num_philosophers * sizeof(int));
    mutex = (pthread_mutex_t*)malloc(num_philosophers * sizeof(pthread_mutex_t));
    cond = (pthread_cond_t*)malloc(num_philosophers * sizeof(pthread_cond_t));
    pthread_t *threads = (pthread_t*)malloc(num_philosophers * sizeof(pthread_t));

    // Initialize
    for (int i = 0; i < num_philosophers; i++) {
        state[i] = THINKING;
        pthread_mutex_init(&mutex[i], NULL);
        pthread_cond_init(&cond[i], NULL);
    }

    // Create threads
    for (int i = 0; i < num_philosophers; i++) {
        int *arg = malloc(sizeof(*arg));
        *arg = i;
        pthread_create(&threads[i], NULL, philosopher, arg);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_philosophers; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < num_philosophers; i++) {
        pthread_mutex_destroy(&mutex[i]);
        pthread_cond_destroy(&cond[i]);
    }
    free(state);
    free(mutex);
    free(cond);
    free(threads);

    return 0;
}
