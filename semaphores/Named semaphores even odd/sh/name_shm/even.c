#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<sys/types.h>
#include<semaphore.h>
#include<sys/mman.h>
#include<sys/stat.h>
#include<unistd.h>

sem_t *sem_read,*sem_even;

int main()
{
    int fd;
    int *shm;

    sem_read = sem_open("/read",0);
    sem_even = sem_open("/even",0);
    
    if(sem_read == -1 || sem_even == -1)
    {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }
    
    fd=shm_open("/su",O_RDWR,0666);

    if(fd==-1)
    {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }

    pritnf("even writer started\n");

    for(int i=0;i<=20;i+=2)
    {
        sem_wait(sem_even);

        *shm=i;

        sem_post(sem_read);
    }

    printf("even writng completed");

    munmap(shm,sizeof(int));
    close(fd);

    sem_close(sem_even);
    sem_close(sem_close);

    return 0;
}