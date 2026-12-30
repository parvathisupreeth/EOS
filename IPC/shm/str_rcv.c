#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/mman.h>
#include<sys/stat.h>
#include<fcntl.h>
// str_receive
char *p;

int main()
{
    int fd;
    fd=shm_open("/shm_str",O_CREAT | O_RDWR ,0666);
    if(fd==-1)
    {
        perror("File Not Found\n");
        exit(EXIT_FAILURE);
    }
    ftruncate(fd,1024);
    p=(char*)mmap(NULL,1024,PROT_READ | PROT_WRITE , MAP_SHARED,fd,0);

    while(1)
    {
        printf("Received string: %s\n", p);
        sleep(1);
    }

    shm_unlink("/shm_str");
    munmap(p,1024);
    close(fd);
    return 0;
}