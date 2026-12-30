#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<sys/types.h>
#include<unistd.h>
#include<mqueue.h>

char buff[64];

struct mq_attr q;

int main()
{
    mqd_t m;

    int sd,rc,close;
    // q.mq_flags=0;
    // q.mq_maxmsg=4;
    // q.mq_msgsize=64;
    // q.mq_curmsgs=0;



    m=mq_open("/desd_mq",O_CREAT | O_RDWR, 0666,&q);

    if(m==-1)
    {
        perror("error:mq_open\n");
        exit(EXIT_FAILURE);
    }

 

    rc=mq_receive(m,buff,64,0);

    if(rc==-1)
    {
        perror("error:mq_receive\n");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s", buff);
    
    close=mq_close(m);
    {
        if(close == -1)
        {
            perror("error: mq_close\n");
            exit(EXIT_FAILURE);
        }
    }
    
    return 0;

}
