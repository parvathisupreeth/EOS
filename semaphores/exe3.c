#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

// signaling semaphore

// int count = 0;
sem_t sem, sem2 ,sem3 ,sem4;

void *th1(void *arg)
{
    sem_wait(&sem4);
    // count++;
    printf("processed forth\n");
    sem_post(&sem);
    return NULL;
}

void *th2(void *arg)
{

    sem_wait(&sem3);

    // count--;
    printf("processed third\n");
    sem_post(&sem4);
    return NULL;
}

void *th3(void *arg)
{

    sem_wait(&sem2);

    printf("processed second\n");

    sem_post(&sem3);
    return NULL;
}

void *th4(void *arg)
{
    // sem_post(&sem);
    sem_wait(&sem);
    printf("processed first\n");
    sem_post(&sem2);
    return NULL;
}

int main()
{
    pthread_t t1, t2, t3 ,t4;
    sem_init(&sem, 0, 1);
    sem_init(&sem2, 0, 0);
    sem_init(&sem3, 0, 0);
    sem_init(&sem4, 0, 0);

    pthread_create(&t1, NULL, th1, NULL);
    pthread_create(&t2, NULL, th2, NULL);
    pthread_create(&t3, NULL, th3, NULL);
    pthread_create(&t4, NULL, th4, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    sem_destroy(&sem);
    sem_destroy(&sem2);
    sem_destroy(&sem3);
    sem_destroy(&sem4);

    return 0;
}
