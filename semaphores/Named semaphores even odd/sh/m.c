#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

sem_t *sem_read, *sem_even, *sem_odd;

int main()
{
        int fd;
        int *shmp;

        // Remove old IPC objects before creating new ones.
        // Do this only when previous processes are not running.
        shm_unlink("/123");
        sem_unlink("/read");
        sem_unlink("/even");
        sem_unlink("/odd");

        // Create semaphores
        sem_read = sem_open("/read", O_CREAT | O_EXCL, 0666, 0);
        sem_even = sem_open("/even", O_CREAT | O_EXCL, 0666, 0);
        sem_odd = sem_open("/odd", O_CREAT | O_EXCL, 0666, 0);

        if(sem_read == SEM_FAILED ||
           sem_even == SEM_FAILED ||
           sem_odd == SEM_FAILED)
        {
                perror("sem_open");
                exit(EXIT_FAILURE);
        }

        // Create shared memory
        fd = shm_open("/123", O_CREAT | O_EXCL | O_RDWR, 0600);

        if(fd == -1)
        {
                perror("shm_open");
                exit(EXIT_FAILURE);
        }

        if(ftruncate(fd, sizeof(int)) == -1)
        {
                perror("ftruncate");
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

        printf("READER STARTED\n");

        // Read numbers in numerical order
        for(int i = 0; i <= 21; i++)
        {
                if(i % 2 == 0)
                {
                        sem_post(sem_even);
                }
                else
                {
                        sem_post(sem_odd);
                }

                sem_wait(sem_read);

                printf("%d ", *shmp);
                fflush(stdout);
        }

        printf("\nREADING COMPLETED\n");

        // Cleanup
        munmap(shmp, sizeof(int));
        close(fd);

        sem_close(sem_read);
        sem_close(sem_even);
        sem_close(sem_odd);

        shm_unlink("/123");

        sem_unlink("/read");
        sem_unlink("/even");
        sem_unlink("/odd");

        return 0;
}
