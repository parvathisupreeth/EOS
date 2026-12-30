#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <semaphore.h>

sem_t *sem_odd, *sem_read;

int main()
{
    int fd;
    int shm;

    sem_odd = sem_open("/odd", 0);
    sem_read = sem_open("/read", 0);

    if (sem_odd == -1 || sem_odd == -1)
    {
        perror("sem_open");
        exit(EXIT_FAILURE);
    }

    fd = shm_open("/su", O_RDWR, 0666);

    if (fd == -1)
    {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }

    shm = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE | MAP_SHARED, fd, 0);

    if (shm == -1)
    {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    printf("ODD WRITER STARTED\n");


    munmap(shm, sizeof(int));
    close(fd);

    sem_close(sem_odd);
    sem_close(sem_read);

    return 0;
}

