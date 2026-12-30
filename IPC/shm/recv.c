// int
// recv.c
#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/mman.h>

int *p;
int main()
{
    int fd;
    fd=shm_open("/shm2",O_CREAT | O_RDWR ,0666);
       if (fd == -1) {
        perror("shm_open failed");
        return 1;
    }
    ftruncate((fd),sizeof(int));
    p =(int*)mmap(NULL,(sizeof(int)),PROT_READ | PROT_WRITE, MAP_SHARED,fd,0);

    while(1)
    {
        printf("recvd count:%d\n",(*p));
        sleep(1);
    }

    shm_unlink("/shm2");
    munmap(p,sizeof(int));
    close(fd);
    return 0;
}


