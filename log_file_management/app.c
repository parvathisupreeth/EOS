//app.c
#include<stdio.h>
#include<fcntl.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>

int main()
{
    int src,des;
    char buff[1024];
    ssize_t n;

    src=open("msg.txt",O_RDWR);
    if(src == -1)
    {
        perror("file doesnt exit\n");
        exit(EXIT_FAILURE);
    }
    n=read(src,buff,sizeof(buff));
    close(src);

    des=open("nmpip",O_WRONLY);
    if(des == -1)
    {
        perror("file doesnt exist\n");
        exit(EXIT_FAILURE);
    }
    write(des,buff,n);
    close(des);

    return 0;
}