// Only your own dedicated input device. Not needed for ordinary desktop apps.
#include <linux/input.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
int main(int argc,char **argv){
    if(argc!=2){fprintf(stderr,"usage: %s /dev/input/eventN\n",argv[0]);return 1;}
    int fd=open(argv[1],O_RDONLY);if(fd<0){perror("open");return 1;}
    struct input_event e;
    while(read(fd,&e,sizeof e)==sizeof e){
        if(e.type==EV_REL||e.type==EV_KEY||e.type==EV_SYN)
            printf("type=%u code=%u value=%d\n",e.type,e.code,e.value);
    }close(fd);return 0;
}
