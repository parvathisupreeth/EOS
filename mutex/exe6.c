#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#include<fcntl.h>
#include<string.h>
#include<stdlib.h>

struct data{
    int a;
    int b;
    int sum;
    int mul;
};

// pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;


void *th1(void *arg)
{
    struct data *d= (struct data *)arg;

    d->sum = d->a + d->b;
    printf("addition: %d\n",d->sum);
    return NULL;

}

void *th2(void *arg)
{
    struct data *d = (struct data*)arg;
    
    d->mul = (d->a)*(d->b);
    printf("mulitiplication:%d\n",d->mul);
    return NULL;

}

void *th3(void *arg)
{
    struct data *d= (struct data *)arg;
    int src;
    char buff[50];
    char buff1[50];
    src=open("report.txt",O_RDWR | O_CREAT | O_APPEND ,0666);
    sprintf(buff,"addition:%d\n",d->sum);
    sprintf(buff1,"multiplication:%d\n",d->mul);

    write(src,buff,strlen(buff));
    write(src,buff1,strlen(buff1));


    return NULL;
}


int main()
{   
    struct data d1;
    printf("Enter 2 nmbrs: ");
    scanf("%d %d",&d1.a,&d1.b);

    pthread_t t1,t2,t3;

    pthread_create(&t1,NULL,th1,&d1);
    pthread_create(&t2,NULL,th2,&d1);
    
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    // sleep(1);

    pthread_create(&t3,NULL,th3,&d1);
    pthread_join(t3,NULL);

    // pthread_mutex_destroy(&lock);
    return 0;
}