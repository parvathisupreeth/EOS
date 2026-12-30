// creating two threads and giving two different functionalities run again and again

#include<stdio.h>
#include<pthread.h>

void *th1(void *arg)
{
    for (int i=0;i<5;i++)
    {
        printf("from thread 1 : %d\n",i);
    }

    return NULL;
}

void *th2(void *arg)
{
    for (char ch='A';ch<='E';ch++)
    {
        printf("from thread 2 : %c\n",ch);
    }

    return NULL;
}

int main()
{
    pthread_t t1,t2;

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    
    printf("Main thread\n");

    return 0;
}