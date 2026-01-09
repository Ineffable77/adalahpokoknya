#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;

// Task pertama
void* task1(void* arg) {
    if (pthread_mutex_trylock(&lock1) == 0) {
        if (pthread_mutex_trylock(&lock2) == 0) {
            printf("Task1: Memegang lock1 dan lock2\n");
            usleep(100000); // 100 ms

            pthread_mutex_unlock(&lock2);
        } else {
            printf("Task1: Gagal memperoleh lock2\n");
        }
        pthread_mutex_unlock(&lock1);
    } else {
        printf("Task1: Gagal memperoleh lock1\n");
    }
    return NULL;
}

// Task kedua
void* task2(void* arg) {
    if (pthread_mutex_trylock(&lock2) == 0) {
        if (pthread_mutex_trylock(&lock1) == 0) {
            printf("Task2: Memegang lock2 dan lock1\n");
            usleep(100000); // 100 ms

            pthread_mutex_unlock(&lock1);
        } else {
            printf("Task2: Gagal memperoleh lock1\n");
        }
        pthread_mutex_unlock(&lock2);
    } else {
        printf("Task2: Gagal memperoleh lock2\n");
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, task1, NULL);
    pthread_create(&thread2, NULL, task2, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}

