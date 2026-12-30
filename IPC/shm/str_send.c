#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/stat.h>
#include<sys/mman.h>
#include<sys/types.h>
#include<stdlib.h>
// str_send
char *p;

int main()
{
    int fd;
    int a=0;

    fd=shm_open("/shm_str",O_CREAT | O_RDWR ,0666);
    if(fd==-1)
    {
        perror("FILE NOT FOUND\n");
        exit(EXIT_FAILURE);

    }
    ftruncate(fd,1024);
    p=(char*)mmap(NULL,1024,PROT_READ | PROT_WRITE ,MAP_SHARED,fd,0);

    while(1)
    {   
        a++;
        snprintf(p,1024, "Hello Message count: %d",a);

        printf("Sending string: %s\n", p);
        sleep(1);
    }

    shm_unlink("/shm_str");
    munmap(p,1024);
    close(fd);

    return 0;
}