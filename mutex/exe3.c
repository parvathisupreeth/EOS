
#include<stdio.h>
#include<pthread.h>

int count = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *th1(void *arg)
{
    for(int i=0;i<20;i++)
    {
        pthread_mutex_lock(&lock);
        printf("%d\n",count);
        count++;        
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main()
{
    pthread_t t1,t2;

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th1,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    printf("FINAL:%d\n",count);
    pthread_mutex_destroy(&lock);

    return 0;


}