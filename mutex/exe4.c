#include<stdio.h>
#include<pthread.h>
#include<unistd.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *th1(void *arg)
{
    
    pthread_mutex_lock(&lock);
    printf("Thread 1 auqired lock\n");
    sleep(1);
    pthread_mutex_unlock(&lock);
    printf("Thread 1 relesed lock\n");
    // pthread_mutex_lock(&lock);
    return NULL;
}

void *th2(void *arg)
{
    
    pthread_mutex_lock(&lock);
    printf("Thread 2 auqired lock\n");
    sleep(1);
    printf("Thread 2 relesed lock\n");
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main()
{
    pthread_t t1,t2;

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    pthread_mutex_destroy(&lock);

    return 0;
}