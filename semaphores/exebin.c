#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>

sem_t sem;

void *th1(void *arg)
{
    printf("thread 1 started\n");
    sleep(2);
    printf("opernation completed\n");

    sem_post(&sem);

    return NULL;
}

void *th2(void *arg)
{
    printf("thread 2 started\n");
    sem_wait(&sem);
    printf("thread 2 recieved signal\n");
    printf("thread 2 performing operation\n ");

    return NULL;
}

int main()
{
    pthread_t t1,t2;

    sem_init(&sem,0,0);

    pthread_create(&t2,NULL,th2,NULL);
    pthread_create(&t1,NULL,th1,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    sem_destroy(&sem);

    return 0;

}