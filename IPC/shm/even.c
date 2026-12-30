#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<sys/mman.h>
#include<sys/stat.h>

int *p;
int main()
{
    int fd;
    fd=shm_open("/ass_shm", O_CREAT | O_RDWR , 0666);
    if(fd==-1)
    {
        perror("shm open failed\n");
        exit(EXIT_FAILURE);
    }

    ftruncate(fd,sizeof(int));
    p=(int*)mmap(NULL,21*(sizeof(int)),PROT_READ | PROT_WRITE ,MAP_SHARED,fd,0);

    for(int i=0;i<21;i++)
    {
        if(i % 2 == 0)
        {
            p[i]=i;
            printf("num : %d\n",i);
        }
    }

    // shm_unlink("/ass_shm");
    munmap(p,sizeof(int));
    close(fd);
    return 0;
}