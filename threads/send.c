#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<fcntl.h>
#include<unistd.h>

int main()
{
    int fifo;
    char buff[4096];
    fifo=open("kings",O_WRONLY);
    // fifo=open("/home/esd-user28/Desktop/supreeth_praneeth/OS/malboro",O_WRONLY);
    if(-1==fifo)
    {
        perror("no fifo file\n");
        exit(EXIT_FAILURE);
    }

    write(fifo,"american\n",10);
    close(fifo);

    fifo=open("malboro",O_RDONLY);
    // fifo=open("/home/esd-user28/Desktop/supreeth_praneeth/OS/malboro",O_RDONLY);
    if(-1==fifo)
    {
        perror("no fifo file\n");
        exit(EXIT_FAILURE);
    }

    read(fifo,buff,sizeof(buff));
    printf("%s",buff);
    close(fifo);

    return 0;

}