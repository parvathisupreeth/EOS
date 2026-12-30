// created a global fun and tried to access with multiple threads 
// acc to code it should run only for once
// actual output will count*no.of threads 
// reasons unsynchrionised 

#include<stdio.h>
#include<pthread.h>

int count = 0;

void *th1(void *arg)
{
    for(int i=0;i<20;i++)
    {
        printf("%d\n",count);
        count++;        
    }
    // return NULL;
}

int main()
{
    pthread_t t1,t2;

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th1,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    printf("FINAL:%d\n",count);

    return 0;

    // pthread_mutex
}