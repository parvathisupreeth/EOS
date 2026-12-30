#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int r1 = 0, r2 = 0;
int a = 0;
int b = 0;
int c = 0;
int sum = 0;

void *th1()
{
    pthread_mutex_lock(&lock);
    printf("before conditional wait\n");
    printf("enter one number: ");
    if (scanf("%d", &a) == 1)
    {
        r1 = 1;
    }
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *th2()
{
    pthread_mutex_lock(&lock);
    printf("before th2 conditional wait\n");
    printf("enter second number: ");
    if (scanf("%d", &b))
    {
        r2 = 1;
    }
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *th3()
{
    pthread_mutex_lock(&lock);
    printf("before th3 got signal\n");
    while (r1 == 0 || r2==0 )
    {
        pthread_cond_wait(&cond, &lock);
    }
    sum = a + b;
    printf("%d", sum);
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main()
{
    pthread_t t1, t2, t3;

    pthread_create(&t1, NULL, th1, NULL);
    pthread_create(&t2, NULL, th2, NULL);
    pthread_create(&t3, NULL, th3, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);
}