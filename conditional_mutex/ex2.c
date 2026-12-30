#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int a = 0;
int b = 0;
int sum = 0;
int ready = 0;

void *th1(void *arg)
{
    printf("\n[TH1] Thread 1 started\n");

    printf("[TH1] Trying to acquire mutex...\n");
    pthread_mutex_lock(&lock);

    printf("[TH1] Mutex acquired!\n");

    printf("[TH1] Enter two numbers:\n");

    if (scanf("%d%d", &a, &b) == 2)
    {
        printf("[TH1] Values received: a = %d, b = %d\n", a, b);

        printf("[TH1] Setting ready = 1\n");
        
        ready = 1;

        printf("[TH1] Sending signal using pthread_cond_signal()\n");
        pthread_cond_signal(&cond);

        printf("[TH1] Signal sent!\n");
    }

    printf("[TH1] Releasing mutex...\n");
    pthread_mutex_unlock(&lock);

    printf("[TH1] Thread 1 exiting\n");

    return NULL;
}

void *th2(void *arg)
{
    printf("\n[TH2] Thread 2 started\n");

    printf("[TH2] Trying to acquire mutex...\n");
    pthread_mutex_lock(&lock);

    printf("[TH2] Mutex acquired!\n");

    printf("[TH2] Checking ready = %d\n", ready);

    while (ready == 0)
    {
        printf("[TH2] ready = 0. Condition not satisfied!\n");

        printf("[TH2] Going to sleep using pthread_cond_wait()\n");

        pthread_cond_wait(&cond, &lock);

        printf("[TH2] WOKE UP!\n");
        printf("[TH2] Mutex reacquired after waking up!\n");

        printf("[TH2] Checking ready again: ready = %d\n", ready);
    }

    printf("[TH2] ready = 1. Condition satisfied!\n");

    sum = a + b;

    printf("[TH2] Calculating sum: %d + %d = %d\n", a, b, sum);

    printf("[TH2] Releasing mutex...\n");
    pthread_mutex_unlock(&lock);

    printf("[TH2] Thread 2 exiting\n");

    return NULL;
}

int main()
{
    pthread_t t1, t2;

    printf("[MAIN] Creating threads...\n");

    pthread_create(&t1, NULL, th1, NULL);
    pthread_create(&t2, NULL, th2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("\n[MAIN] Both threads completed!\n");

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}
