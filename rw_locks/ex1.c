#include<stdio.h>
#include<unistd.h>
#include<pthread.h>

pthread_rwlock_t rwlock;

void *read1(void *arg)
{
    pthread_rwlock_rdlock(&rwlock);
    printf("Reader 1 is active\n");
    sleep(1);
    pthread_rwlock_unlock(&rwlock);
    return NULL;
}

void *read2(void *arg)
{
    pthread_rwlock_rdlock(&rwlock);
    printf("REader 2 is active\n");
    sleep(1);
    pthread_rwlock_unlock(&rwlock);
    return NULL;
}

void *write1(void *arg)
{
    pthread_rwlock_wrlock(&rwlock);
    printf("writer is active\n");
    sleep(1);
    pthread_rwlock_unlock(&rwlock);
    return NULL;
}

int main()
{
    pthread_t t1,t2,t3;

    // pthread_rwlock_init(&rwlock, NULL);

    pthread_create(&t1,NULL,read1,NULL);
    pthread_create(&t2,NULL,read2,NULL);
    pthread_create(&t3,NULL,write1,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_join(t3,NULL);

    pthread_rwlock_destroy(&rwlock);

    return 0;
}