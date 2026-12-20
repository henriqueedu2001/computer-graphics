#include <sys/timerfd.h>
#include <poll.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <errno.h>
int main(void){
    int t=timerfd_create(CLOCK_MONOTONIC,TFD_CLOEXEC);if(t<0)return 1;
    struct itimerspec ts={.it_interval={1,0},.it_value={1,0}};
    if(timerfd_settime(t,0,&ts,NULL)){close(t);return 1;}
    struct pollfd f[]={{0,POLLIN,0},{t,POLLIN,0}};
    puts("Enter to quit");
    for(;;){
        if(poll(f,2,-1)<0){if(errno==EINTR)continue;break;}
        if(f[0].revents&(POLLIN|POLLHUP|POLLERR))break;
        if(f[1].revents&POLLIN){uint64_t n;if(read(t,&n,8)==8)printf("ticks=%llu\n",(unsigned long long)n);}
    }close(t);return 0;
}
