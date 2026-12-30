#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <mqueue.h>

char buff[64];

struct mq_attr q;

int main()
{
    mqd_t m;
    int rsv, sd, close;
    q.mq_flags=0;
    q.mq_maxmsg=4;
    q.mq_msgsize=64;
    q.mq_curmsgs=0;

    m = mq_open("/desd_mq", O_CREAT | O_RDWR, 0666, &q);
    if (-1 == m)
    {
        perror("Error:mq_open\n");
        exit(EXIT_FAILURE);
    }

    sd = mq_send(m, "Hello1\n", 7, 0);
    if (-1 == sd)
    {
        perror("error :mq_send\n");
        exit(EXIT_FAILURE);
    }
    
    sd = mq_send(m, "Hello2\n", 7, 0);
    if (-1 == sd)
    {
        perror("error :mq_send\n");
        exit(EXIT_FAILURE);
    }
    sd = mq_send(m, "Hello3\n", 7, 0);
    if (-1 == sd)
    {
        perror("error :mq_send\n");
        exit(EXIT_FAILURE);
    }
    sd = mq_send(m, "Hello4\n", 7, 0);
    if (-1 == sd)
    {
        perror("error :mq_send\n");
        exit(EXIT_FAILURE);
    }

    close = mq_close(m);
    {
        if (close == -1)
        {
            perror("error:mq_close\n");
            exit(EXIT_FAILURE);
        }
    }
    return 0;
}