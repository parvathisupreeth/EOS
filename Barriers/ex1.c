#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>


pthread_barrier_t bar;

void *th1(void *arg)
{
    printf("thread 1 start\n");
    sleep(2);
    printf("thread 1 end\n");
    pthread_barrier_wait(&bar);
    printf("th1 after barrier\n");
    return NULL;
}

void *th2(void *arg)
{
    printf("thread 2 start\n");
    sleep(3);
    printf("thread 2 end\n");
    pthread_barrier_wait(&bar);
    printf("th2 after barrier\n");
    return NULL;
}

void *th3(void *arg)
{
    printf("thread 3 start\n");
    sleep(4);
    printf("thread 3 end\n");
    pthread_barrier_wait(&bar);
    printf("th3 after barrier\n");
    return NULL;
}

int main()
{
    pthread_t t1,t2,t3;
    pthread_barrier_init(&bar,NULL,3);

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);
    pthread_create(&t3,NULL,th3,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_join(t3,NULL);

    pthread_barrier_destroy(&bar);

    return 0;
}