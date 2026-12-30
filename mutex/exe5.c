#include<stdio.h>
#include<pthread.h>
#include<unistd.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *th1(int *num1)
{
    pthread_mutex_lock(&lock);
    printf("num1 : %d\n",*num1);
    pthread_mutex_unlock(&lock);

    return NULL;
}

// void *th2(void *arg)
// {
//     pthread_mutex_lock(&lock);
    
//     pthread_mutex_unlock(&lock);
// }

int main()
{
    int a=5;
    
    pthread_t t1;

    pthread_create(&t1,NULL,th1,&a);

    pthread_join(t1,NULL);

    return 0;
}