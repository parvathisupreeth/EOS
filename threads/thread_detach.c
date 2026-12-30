#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>

void *thread_function(void *arg)
{
    sleep(5);
    printf("thread is running\n");
    return NULL;
}

int main()
{
    pthread_t thread;
    pthread_attr_t attr;
    int ret;

    //initalization 
    ret=pthread_attr_init(&attr);
    if(ret != 0)
    {
        perror("Thread_attr_init");
        exit(EXIT_FAILURE);
    }

    //set detach state
    ret=pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_DETACHED);
    if(ret!=0)
    {
        perror("pthread_attr_setdetachstate");
        exit(EXIT_FAILURE);
    }
    pthread_create(&thread, &attr, thread_function, NULL);

    ret=pthread_attr_destroy(&attr);
    if(ret!=0)
    {
        perror("pthread_attr_destroy");
        exit(EXIT_FAILURE);
    }

    printf("Main thread continues to execute\n");

    //pthread_join(thread,NULL);

    return 0;
}