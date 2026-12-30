#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#include<semaphore.h>

//Binary semaphore starts with 1

sem_t sem;
int count=0;

void *th1(void *arg)
{
    while(1){
    // sem_post(&sem);
    sem_wait(&sem);
    count++;
    printf("INC:%d\n",count);
    sem_post(&sem);
    }
    return NULL;
}
void *th2(void *arg)
{
    while(1)
    {
        sem_wait(&sem);
        count--;
        printf("DEC:%d\n",count);
        sem_post(&sem);

    }
    return NULL;
}

int main()
{
    pthread_t t1,t2;
    sem_init(&sem,0,1);

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    sem_destroy(&sem);

    return 0;
}