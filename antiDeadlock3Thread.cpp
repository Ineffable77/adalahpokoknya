#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock1;
pthread_mutex_t lock2;
pthread_mutex_t lock3;

// Thread 1
void* task1(void* arg) {
    pthread_mutex_lock(&lock1);
    printf("Task1: Mengunci lock1\n");

    pthread_mutex_lock(&lock2);
    printf("Task1: Mengunci lock2\n");

    pthread_mutex_lock(&lock3);
    printf("Task1: Mengunci lock3\n");

    sleep(1);

    pthread_mutex_unlock(&lock3);
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

// Thread 2
void* task2(void* arg) {
    pthread_mutex_lock(&lock1);
    printf("Task2: Mengunci lock1\n");

    pthread_mutex_lock(&lock2);
    printf("Task2: Mengunci lock2\n");

    pthread_mutex_lock(&lock3);
    printf("Task2: Mengunci lock3\n");

    sleep(1);

    pthread_mutex_unlock(&lock3);
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

// Thread 3
void* task3(void* arg) {
    pthread_mutex_lock(&lock1);
    printf("Task3: Mengunci lock1\n");

    pthread_mutex_lock(&lock2);
    printf("Task3: Mengunci lock2\n");

    pthread_mutex_lock(&lock3);
    printf("Task3: Mengunci lock3\n");

    sleep(1);

    pthread_mutex_unlock(&lock3);
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    pthread_mutex_init(&lock1, NULL);
    pthread_mutex_init(&lock2, NULL);
    pthread_mutex_init(&lock3, NULL);

    pthread_create(&t1, NULL, task1, NULL);
    pthread_create(&t2, NULL, task2, NULL);
    pthread_create(&t3, NULL, task3, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_mutex_destroy(&lock1);
    pthread_mutex_destroy(&lock2);
    pthread_mutex_destroy(&lock3);

    return 0;
}

