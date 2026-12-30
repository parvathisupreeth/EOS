#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

sem_t *sem_read, *sem_even;

int main()
{
        int fd;
        int *shmp;

                // Open existing semaphores

        sem_read = sem_open("/read", 0);
        sem_even = sem_open("/even", 0);

        if(sem_read == SEM_FAILED || sem_even == SEM_FAILED)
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

        printf("EVEN WRITER STARTED\n");

        for(int i = 0; i <= 20; i += 2)
        {
                sem_wait(sem_even);

                *shmp = i;

                sem_post(sem_read);
        }

        printf("EVEN WRITING COMPLETED\n");

        // Cleanup
        munmap(shmp, sizeof(int));
        close(fd);

        sem_close(sem_even);
        sem_close(sem_read);

        return 0;
}
