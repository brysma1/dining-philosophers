#define _POSIX_C_SOURCE 200809L
#include <bits/types/struct_timespec.h>
#include <err.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define PHILOSOPHER_COUNT 4

typedef sem_t eating_fork;

typedef struct _philosopher_routine_args {
    unsigned int id;
    eating_fork *left_fork;
    eating_fork *right_fork;
} philosopher_routine_args;

static eating_fork     forks[PHILOSOPHER_COUNT];
static char            running       = 1;
static pthread_mutex_t running_mutex = PTHREAD_MUTEX_INITIALIZER;

void running_store(char value) {
    pthread_mutex_lock(&running_mutex);
    running = value;
    pthread_mutex_unlock(&running_mutex);
}

char running_load(void) {
    char v;
    pthread_mutex_lock(&running_mutex);
    v = running;
    pthread_mutex_unlock(&running_mutex);
    return v;
}

unsigned char rand_byte(void) {
    FILE         *rand_file;
    unsigned char random_number;

    rand_file = fopen("/dev/urandom", "r");
    fread(&random_number, sizeof random_number, 1, rand_file);

    fclose(rand_file);
    return random_number;
}

void *philosopher_routine(void *_args) {
    struct timespec           time        = {0};
    philosopher_routine_args *args        = _args;
    char                      is_starving = 0;

    time.tv_nsec = rand_byte() + 500;
    nanosleep(&time, NULL);

    while (running_load()) {
        if (!is_starving || rand_byte() & 1) {
            time.tv_nsec = rand_byte();
            if (!is_starving) time.tv_nsec += 2000;

            nanosleep(&time, NULL);
        }

        if (rand_byte() & 1) {
            if (sem_trywait(args->left_fork)) {
                if (errno == EAGAIN) {
                    is_starving = 1;
                    continue;
                } else {
                    perror("sem_trywait");
                    exit(1);
                }
            }

            if (sem_trywait(args->right_fork)) {
                if (errno == EAGAIN) {
                    sem_post(args->left_fork);
                    is_starving = 1;
                    continue;
                } else {
                    perror("sem_trywait");
                    exit(1);
                }
            }

        } else {
            if (sem_trywait(args->right_fork)) {
                if (errno == EAGAIN) {
                    is_starving = 1;
                    continue;
                } else {
                    perror("sem_trywait");
                    exit(1);
                }
            }

            if (sem_trywait(args->left_fork)) {
                if (errno == EAGAIN) {
                    sem_post(args->right_fork);
                    is_starving = 1;
                    continue;
                } else {
                    perror("sem_trywait");
                    exit(1);
                }
            }
        }

        time.tv_nsec = rand_byte() + 1000;
        nanosleep(&time, NULL);

        printf("%d,%ld\n", args->id, time.tv_nsec);
        is_starving = 0;

        sem_post(args->left_fork);
        sem_post(args->right_fork);
    }
    pthread_exit(NULL);
}

int main(void) {
    unsigned int             i;
    pthread_t                philosophers_threads[PHILOSOPHER_COUNT];
    philosopher_routine_args philosophers_argument[PHILOSOPHER_COUNT];

    for (i = 0; i < PHILOSOPHER_COUNT; ++i) {
        errno = 0;
        if (sem_init(&forks[i], 0, 1)) {
            perror("sem_init");
            exit(1);
        }
    }

    for (i = 0; i < PHILOSOPHER_COUNT; ++i) {
        philosophers_argument[i].left_fork  = &forks[i];
        philosophers_argument[i].right_fork = &forks[(i + 1) % PHILOSOPHER_COUNT];
        philosophers_argument[i].id         = i + 1;

        if (pthread_create(&philosophers_threads[i], NULL, philosopher_routine,
                           &philosophers_argument[i])) {
            return 1;
        }
    }

    sleep(2);
    running_store(0);
    for (i = 0; i < PHILOSOPHER_COUNT; ++i) {
        pthread_join(philosophers_threads[i], NULL);
    }

    return 0;
}
