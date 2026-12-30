#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<semaphore.h>

sem_t sem;

void *th1(void *arg)
{
    printf("i am th1\n");
    printf("waiting for the signal\n");
    sem_wait(&sem);
    printf("got the signal from th2\n");
    printf("done with th1\n");
    return NULL;
}

void *th2(void *arg)
{
    printf("i am th2\n");
    printf("i will send the signal\n");
    sem_post(&sem);
    printf("sent the signal\n");
    printf("done with th2\n");

    return NULL;
}

int main()
{
    pthread_t t1,t2;

    sem_init(&sem,0,0);

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    sem_destroy(&sem);

    return 0;
}