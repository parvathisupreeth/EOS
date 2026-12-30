#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct data
{
    int a;
    int b;
    int sum;
    int mux;
};

void *th1(void *arg)
{
    struct data *d = (struct data *) arg;

    d->sum = d->a+d->b;
    printf("getting add from thread1 %d\n",d->sum);

    return (int*)d->sum;
    // return NULL;
}

void *th2(void *arg)
{
    struct data *d = (struct data *) arg;

    d->mux = (d->a)*(d->b);
    printf("getting mux from thread2 %d\n",d->mux);

    return (int*)d->mux;
    // return NULL;
}

int main()
{
    struct data d1;
    pthread_t t1,t2;
    int r1,r2;

    printf("enter two numbers:");
    scanf("%d %d",&d1.a,&d1.b);
  
    pthread_create(&t1, NULL, th1, &d1);
    pthread_create(&t2, NULL, th2, &d1);

    pthread_join(t1,&r1);
    pthread_join(t2,&r2);

    printf("sum from main %d\n",r1);
    printf("mux from main %d\n",r2);
    printf("sum from main through struct %d\n",d1.sum);
    printf("mux from main through struct %d\n",d1.mux);

    return 0;
}