#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

// signaling semaphore

int count = 0;
sem_t sem, sem2;

void *th1(void *arg)
{
    sem_wait(&sem2);
    count++;
    printf("Inc:%d\n", count);
    sem_post(&sem);
    return NULL;
}

void *th2(void *arg)
{

    sem_wait(&sem);
    count--;
    printf("dec:%d\n", count);
    sem_post(&sem2);
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    sem_init(&sem, 0, 1);
    sem_init(&sem2, 0, 0);

    pthread_create(&t1, NULL, th1, NULL);
    pthread_create(&t2, NULL, th2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&sem);

    return 0;
}
