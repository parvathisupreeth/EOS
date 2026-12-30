#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>
#include<unistd.h>
//recursive lock
pthread_mutex_t lock;
int a=1;
void *th1(void *arg)
{
    pthread_mutex_lock(&lock);
    printf("1.first lock\n");
    pthread_mutex_lock(&lock);
    printf("1.second lock\n");
    sleep(1);
    printf("1.first unlock initatied\n");
    // pthread_mutex_unlock(&lock);
    printf("1.seond unlock initatied\n");
    printf("1\n");
    pthread_mutex_unlock(&lock);
    printf("1\n");
    return NULL;
}
// recursive mutex lo 2nd unlock cheyakapothe ade aa process complete chesi aagutade 

void *th2(void *arg)
{
    pthread_mutex_lock(&lock);
    printf("first lock thread2\n");
    printf("first unlock initatied thread 2\n");
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main()
{
    pthread_t t1,t2;
    pthread_mutexattr_t att1;

    pthread_mutexattr_init(&att1);

    pthread_mutexattr_settype(&att1,PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&lock,&att1);

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    pthread_mutex_destroy(&lock);
    pthread_mutexattr_destroy(&att1);

    return 0;
}