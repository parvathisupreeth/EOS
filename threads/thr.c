#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>
#include<unistd.h>

void *thread(void *date)
{
    // sleep(5);
    printf("Inside thread\n");
}

int main()
{
    pthread_t id;
    printf("before thread creation\n");
    pthread_create(&id,NULL,thread,NULL);
    sleep(3);
    // pthread_join(id,NULL);
    printf("After thread joining\n");
}
