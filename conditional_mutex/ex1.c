#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int ready = 0;
int a = 0;
int b = 0;
int sum = 0;

void *th1(void *arg)
{
    pthread_mutex_lock(&lock);
    printf("Enter two numbers\n");
    if (scanf("%d%d", &a, &b))
    {
        printf("values are %d , %d\n", a, b);
        ready = 1;
        int r = pthread_cond_signal(&cond);
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *th2(void *arg)
{
    pthread_mutex_lock(&lock);
    printf("before conditonal wait\n");
    while (ready == 0)
    {
        pthread_cond_wait(&cond, &lock);
    }
    printf("unlocked \n");
    sum = a + b;
    printf("%d", sum);
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main()
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, th1, NULL);
    pthread_create(&t2, NULL, th2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}