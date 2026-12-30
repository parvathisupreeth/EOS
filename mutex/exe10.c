#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>
#include<errno.h>

pthread_mutex_t lock;

void *th1(void *arg)
{
    int ret;
    printf("start\n");
    ret=pthread_mutex_lock(&lock);

    if(ret==0)
    {
        printf("first lock\n");
    }
    ret=pthread_mutex_lock(&lock);
    if(ret==EDEADLK)
    {
        printf("error detected\n");
    }
    else
    {
        printf("second lock returned\n");
    }
    pthread_mutex_unlock(&lock);
    printf("first lock release\n");


    return NULL;
}

int main()
{
    pthread_t t1;
    pthread_mutexattr_t att1;
    pthread_mutexattr_init(&att1);
    pthread_mutexattr_settype(&att1,PTHREAD_MUTEX_ERRORCHECK);
    pthread_mutex_init(&lock,&att1);
    pthread_mutexattr_destroy(&att1);
    pthread_create(&t1,NULL,th1,NULL);
    pthread_join(t1,NULL);
    pthread_mutex_destroy(&lock);

    return 0;
}