#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

sem_t *sem_read, *sem_odd;

int main()
{
        int fd;
        int *shmp;

        // Open existing semaphores
        sem_read = sem_open("/read", 0);
        sem_odd = sem_open("/odd", 0);

        if(sem_read == SEM_FAILED || sem_odd == SEM_FAILED)
        {
                perror("sem_open");
                exit(EXIT_FAILURE);
        }

        // Open existing shared memory
        fd = shm_open("/123", O_RDWR, 0600);

        if(fd == -1)
        {
                perror("shm_open");
                exit(EXIT_FAILURE);
        }

        // Map shared memory
        shmp = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                    MAP_SHARED, fd, 0);

        if(shmp == MAP_FAILED)
        {
                perror("mmap");
                exit(EXIT_FAILURE);
        }

        printf("ODD WRITER STARTED\n");

        for(int i = 1; i <= 21; i += 2)
        {
                sem_wait(sem_odd);

                *shmp = i;

                sem_post(sem_read);
        }

        printf("ODD WRITING COMPLETED\n");

        // Cleanup
        munmap(shmp, sizeof(int));
        close(fd);

        sem_close(sem_odd);
        sem_close(sem_read);

        return 0;
}
