// recursive locks 
#include<stdio.h>
#include<pthread.h>

pthread_mutex_t lock;//leave this later we can init it with variables

void *th1(void *arg)
{
    pthread_mutex_lock(&lock);
    printf("first lock\n");
    pthread_mutex_lock(&lock);
    printf("second lock\n");
    
    pthread_mutex_unlock(&lock);
    printf("first lock release\n");
    pthread_mutex_unlock(&lock);
    printf("second lock release\n");

    return NULL;
}

void *th2(void *arg)
{
    pthread_mutex_lock(&lock);
    printf("in thread 2\n");
    pthread_mutex_unlock(&lock);

    return NULL;
}
int main()
{
    pthread_t t1,t2;
    pthread_mutexattr_t attr;

    pthread_mutexattr_init(&attr);

    pthread_mutexattr_settype(&attr,PTHREAD_MUTEX_RECURSIVE);

    pthread_mutex_init(&lock,&attr);//important line
    
    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);
    
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    
    pthread_mutexattr_destroy(&attr);
    pthread_mutex_destroy(&lock);

    return 0;
}