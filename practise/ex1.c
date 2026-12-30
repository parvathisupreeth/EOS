#include<stdio.h>
#include<unistd.h>


int main()
{
    fork() && fork() || fork();
    printf("x\n");
    return 0;
}