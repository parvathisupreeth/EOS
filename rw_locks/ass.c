// #write a program to
// craete 3 read threads(dst.txt)
//     2 write threads
// create a copy file using threads (src.txt)
//     3 reads should happen simlutaneously
//     1 thread should write at once
//     use system calls and rwlocks

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <semaphore.h>

// int src, des, n, cpy;
// char buff[50];
// sem_t r_sem;
pthread_rwlock_t rwlock;

void *read1(void *arg)
{
    int src,n;
    char buff[50];
    printf("inside read1\n");

    pthread_rwlock_rdlock(&rwlock);

    printf("read 1 thread is locked\n");
    src = open("target.txt", O_RDONLY);
    if (src == -1)
    {
        perror("src file not found\n");
        exit(EXIT_FAILURE);
    }

    n = read(src, buff, sizeof(buff));
    if (n > 0)
    {
        buff[n] = '\0';
        printf("read from 1: %s",buff);
    
    }

    close(src);
    sleep(1);
    printf("unlocking read1 thread\n");
    pthread_rwlock_unlock(&rwlock);
    printf("last of read1 thread\n");
    return NULL;
}
void *read2(void *arg)
{
    int src,des,n;
    char buff[50];
    printf("inside read2\n");
    pthread_rwlock_rdlock(&rwlock);

    printf("read 2 thread is locked\n");
    src = open("target.txt", O_RDONLY);
    if (src == -1)
    {
        perror("src file not found\n");
        exit(EXIT_FAILURE);
    }
    n = read(src, buff, sizeof(buff));
    if (n > 0)
    {
        buff[n] = '\0';
        printf("read from 2: %s",buff);
    }
    close(src);
    sleep(1);
    printf("unlocking read2 thread\n");
    pthread_rwlock_unlock(&rwlock);
    printf("last of read2 thread\n");
    return NULL;
}
void *read3(void *arg)
{
    int src,des;
    int n;
    char buff[50];
    printf("inside read3\n");
    // sem_wait(&r_sem);
    pthread_rwlock_rdlock(&rwlock);

    printf("read 3 thread is locked\n");
    src = open("target.txt", O_RDONLY);
    if (src == -1)
    {
        perror("src file not found\n");
        exit(EXIT_FAILURE);
    }
    n = read(src, buff, sizeof(buff));
    if (n > 0)
    {
        buff[n] = '\0';
        printf("read from 3: %s",buff);
    }
    close(src);
    sleep(1);
    printf("unlocking read3 thread\n");
    pthread_rwlock_unlock(&rwlock);
    printf("last of read3 thread\n");
    return NULL;
}
void *write1(void *arg)
{
    int src,des,cpy;
    char buff[50];

    printf("inside write 1\n");
    pthread_rwlock_wrlock(&rwlock);
    printf("write thread 1 locked \n");

    des = open("target.txt", O_CREAT | O_APPEND | O_RDWR, 0666);
    if (des == -1)
    {
        perror("file not found\n");
        exit(EXIT_FAILURE);
    }
    cpy = open("copy.txt", O_CREAT | O_APPEND | O_RDWR, 0666);
    if (cpy == -1)
    {
        perror("copy file not found\n");
        exit(EXIT_FAILURE);
    }

    sprintf(buff, "hello writing from thread 1\n");

    write(des, buff, strlen(buff));
    printf("writing into file is done from wr1\n");
    write(cpy, buff, strlen(buff));
    printf("creating a copy from wr1 is done\n");
    sleep(1);
    close(des);
    printf("unlocking write 1 thread\n");
    pthread_rwlock_unlock(&rwlock);
    printf("last of write 1 thread\n");
    return NULL;
}
void *write2(void *arg)
{
    int src,des,cpy;
    char buff[50];

    printf("inside write 2\n");
    pthread_rwlock_wrlock(&rwlock);
    printf("write thread 2 locked \n");

    des = open("target.txt", O_CREAT | O_APPEND | O_RDWR, 0666);
    if (des == -1)
    {
        perror("file not found\n");
        exit(EXIT_FAILURE);
    }
    cpy = open("copy.txt", O_CREAT | O_APPEND | O_RDWR, 0666);
    if (cpy == -1)
    {
        perror("copy file not found\n");
    }

    sprintf(buff, "world writing from thread 2\n");
    write(des, buff, strlen(buff));
    printf("writing into file is done from wr2\n");
    write(cpy, buff, strlen(buff));
    printf("creating a copy from wr2 is done\n");
    sleep(1);
    close(des);
    printf("unlocking write 2 thread\n");
    pthread_rwlock_unlock(&rwlock);
    printf("last of write 2 thread\n");
    return NULL;
}

int main()
{
    pthread_t t1, t2, t3, t4, t5;
    // sem_init(&r_sem, 0, 1);
    pthread_rwlock_init(&rwlock, NULL);

    pthread_create(&t1, NULL, read1, NULL);
    pthread_create(&t2, NULL, read2, NULL);
    pthread_create(&t3, NULL, read3, NULL);
    pthread_create(&t4, NULL, write1, NULL);
    pthread_create(&t5, NULL, write2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);
    pthread_join(t5, NULL);

    pthread_rwlock_destroy(&rwlock);
    // sem_destroy(&r_sem);

    return 0;
}