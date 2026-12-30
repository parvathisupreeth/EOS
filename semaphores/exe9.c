#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>

sem_t sem;

void *smp1(void *arg)
{
    int id = *(int *)arg;
    printf("thread %d is waiting\n",id);
    sem_wait(&sem);
    printf("thread %d acquired resource\n",id);
    sleep(2);
    printf("thread %d released resource\n",id);
    sem_post(&sem);

    return NULL;
}

int main()
{
    pthread_t t[5];
    int id[5];

    sem_init(&sem,0,3);

    for(int i=0;i<5;i++)
    {
        id[i]=i+1;
        pthread_create(&t[i],NULL,smp1,&id[i]);
    }

    for(int i=0;i<5;i++)
    {
        pthread_join(t[i],NULL);
    }

    sem_destroy(&sem);

    return 0;
}