//logger.c
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<fcntl.h>
#include<pthread.h>

int src,des;
char buff[1024];
ssize_t n;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *th1(void *arg)
{
    pthread_mutex_lock(&lock);

    src=open("nmpip",O_RDONLY);
    if(src == -1)
    {
        perror("File doesnt exist");
        exit(EXIT_FAILURE);
    }
    n=read(src,buff,1024);
    close(src);

    pthread_mutex_unlock(&lock);
    return NULL;
}

void *th2(void *arg)
{
    sleep(2);
    pthread_mutex_lock(&lock);

    des=open("app.log",O_WRONLY );
    if(des == -1)
    {
        perror("File doesnt exist");
        exit(EXIT_FAILURE);
    }
    write(des,buff,n);
    close(des);

    pthread_mutex_unlock(&lock);
    return NULL;
}

// void *th3(void *arg)
// {
//     return NULL;
// }

int main()
{
    pthread_t t1,t2;

    pthread_create(&t1,NULL,th1,NULL);
    pthread_create(&t2,NULL,th2,NULL);
    // pthread_create(&t3,NULL,th3,NULL);
    
    
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    // pthread_join(t3,NULL);

    return 0;
}