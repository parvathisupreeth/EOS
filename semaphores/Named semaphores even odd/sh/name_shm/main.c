#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

sem_t *sem_read, *sem_even, *sem_odd;

int main()
{
    int fd;
    int *shm;

    shm_unlink("/su");
    sem_unlink("/read");
    sem_unlink("/even");
    sem_unlink("/odd");

    sem_read = sem_open("/read", O_CREAT | O_RDWR, 0666, 0);
    sem_even = sem_open("/even", O_CREAT | O_RDWR, 0666, 0);
    sem_odd = sem_open("/odd", O_CREAT | O_RDWR, 0666, 0);

    if (sem_read == -1 || sem_even == -1 || sem_read == -1)
    {
        perror("sem_open");
        exit(EXIT_FAILURE);
    }

    fd = shm_open("/su", O_CREAT | O_RDWR, 0666);

    if (fd == -1)
    {
        perror("sh_open");
        exit(EXIT_FAILURE);
    }

    ftruncate(fd, sizeof(int));

    shm = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    if (shm == -1)
    {
        perror("sh_open");
        exit(EXIT_FAILURE);
    }

    printf("READER STARTED\n");

    for(int i=0;i<=21;i++)
    {
        if(i%2==0)
        {
            sem_post(sem_even);
        }
        else 
        {
            sem_post(sem_odd);
        }

        sem_Wait(sem_read);
        printf("%d",*shm);

    }
    printf("\n reading completed \n");

    munmap(shm, sizeof(int));
    close(fd);

    sem_close(sem_read);
    sem_close(sem_even);
    sem_close(sem_odd);

    shm_unlink("/su");

    sem_unlink("/read");
    sem_unlink("/even");
    sem_unlink("/odd");

    return 0;
}