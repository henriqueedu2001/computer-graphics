#define _GNU_SOURCE
// Minimal Wayland v1 client: fixed-size artwork, no toolkit/libwayland.
// Does not bind interfaces sending FDs (e.g. wl_keyboard).
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
static int sock;
static uint32_t comp,shm,wm;
static int done,closed,configured;
static int width=320,height=200;
static void fail(const char *s){perror(s);exit(1);}
static void protocol(const char *s){fprintf(stderr,"%s\n",s);exit(1);}
static void write_all(const void *p,size_t n){
    const char *b=p;while(n){ssize_t k=write(sock,b,n);if(k<0&&errno==EINTR)continue;if(k<=0)fail("write");b+=k;n-=k;}
}
static void read_all(void *p,size_t n){
    char *b=p;while(n){ssize_t k=read(sock,b,n);if(k<0&&errno==EINTR)continue;if(k<=0)protocol("socket closed/read error");b+=k;n-=k;}
}
static void req(uint32_t obj,uint16_t op,const uint32_t *args,size_t n,int fd){
    uint32_t b[128]={obj,((uint32_t)(8+4*n)<<16)|op};
    if(n>126)protocol("request too large");
    if(n)memcpy(b+2,args,n*4);
    size_t len=8+4*n;
    if(fd<0){write_all(b,len);return;}
    struct iovec iov={b,len};
    union {struct cmsghdr align; char buf[CMSG_SPACE(sizeof(int))];} c={0};
    struct msghdr m={.msg_iov=&iov,.msg_iovlen=1,.msg_control=c.buf,.msg_controllen=sizeof c.buf};
    struct cmsghdr *h=CMSG_FIRSTHDR(&m);h->cmsg_level=SOL_SOCKET;h->cmsg_type=SCM_RIGHTS;h->cmsg_len=CMSG_LEN(sizeof fd);memcpy(CMSG_DATA(h),&fd,sizeof fd);
    ssize_t k;do{k=sendmsg(sock,&m,MSG_NOSIGNAL);}while(k<0&&errno==EINTR);
    if(k<=0)fail("sendmsg");
    if((size_t)k<len)write_all((char*)b+k,len-k);
}
#define R0(id,op) req(id,op,NULL,0,-1)
#define R(id,op,...) do{uint32_t a[]={__VA_ARGS__};req(id,op,a,sizeof a/4,-1);}while(0)
static void bind_global(uint32_t name,const char *iface,uint32_t id){
    uint32_t a[64]={name,(uint32_t)strlen(iface)+1};
    size_t n=(a[1]+3)/4;memcpy(a+2,iface,a[1]);a[2+n]=1;a[3+n]=id;
    req(2,0,a,4+n,-1);
}
static void receive(void){
    uint32_t h[2];read_all(h,8);size_t bytes=h[1]>>16;unsigned op=h[1]&65535;
    if(bytes<8||bytes%4)protocol("invalid header");
    uint32_t b[16384];read_all(b,bytes-8);size_t n=(bytes-8)/4;
    if(h[0]==1&&op==0)protocol("wl_display.error");
    if(h[0]==3&&op==0)done=1;
    if(h[0]==2&&op==0&&n>=3){
        size_t len=b[1],pad=(len+3)/4;
        if(!len||2+pad>=n||((char*)(b+2))[len-1]!=0)protocol("invalid global");
        const char *s=(char*)(b+2);
        if(!strcmp(s,"wl_compositor"))comp=b[0];
        if(!strcmp(s,"wl_shm"))shm=b[0];
        if(!strcmp(s,"xdg_wm_base"))wm=b[0];
    }
    if(h[0]==6&&op==0&&n>=1)R(6,3,b[0]); // ping -> pong
    if(h[0]==9&&op==0&&n>=3){ // toplevel configure
        if((int32_t)b[0]>0)width=(int32_t)b[0];
        if((int32_t)b[1]>0)height=(int32_t)b[1];
    }
    if(h[0]==9&&op==1)closed=1;
    if(h[0]==8&&op==0&&n>=1){R(8,4,b[0]);configured=1;}
}
int main(void){
    signal(SIGPIPE,SIG_IGN);
    const char *display=getenv("WAYLAND_DISPLAY"),*runtime=getenv("XDG_RUNTIME_DIR");
    if(!display)display="wayland-0";
    struct sockaddr_un a={.sun_family=AF_UNIX};int n;
    if(display[0]=='/')n=snprintf(a.sun_path,sizeof a.sun_path,"%s",display);
    else {if(!runtime)protocol("XDG_RUNTIME_DIR missing");n=snprintf(a.sun_path,sizeof a.sun_path,"%s/%s",runtime,display);}
    if(n<0||(size_t)n>=sizeof a.sun_path)protocol("socket path too long");
    sock=socket(AF_UNIX,SOCK_STREAM|SOCK_CLOEXEC,0);if(sock<0)fail("socket");
    if(connect(sock,(void*)&a,sizeof a)<0)fail("connect");
    R(1,1,2);R(1,0,3);while(!done)receive();
    if(!comp||!shm||!wm)protocol("missing globals");
    bind_global(comp,"wl_compositor",4);bind_global(shm,"wl_shm",5);bind_global(wm,"xdg_wm_base",6);
    R(4,0,7);R(6,2,8,7);R(8,1,9); // surface, xdg_surface, toplevel
    R(9,7,320,200);R(9,8,320,200); // max/min size hints
    R0(7,6); // first commit, no buffer
    uint32_t next=10;
    while(!closed){
        while(!configured&&!closed)receive();
        if(closed)break;
        configured=0;
        if(width<1||height<1||width>8192||height>8192)protocol("invalid dimensions");
        int stride=width*4,size=stride*height;
        int fd=memfd_create("pixels",MFD_CLOEXEC);if(fd<0||ftruncate(fd,size))fail("memfd");
        uint32_t *p=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);if(p==MAP_FAILED)fail("mmap");
        for(int y=0;y<height;y++)for(int x=0;x<width;x++)p[y*width+x]=(x>width/4&&x<3*width/4&&y>height/3&&y<2*height/3)?0xff3c82f0:0xff152238;
        uint32_t pool=next++,buf=next++;
        uint32_t args[]={pool,(uint32_t)size};req(5,0,args,2,fd);close(fd);
        R(pool,0,buf,0,width,height,stride,1); // XRGB8888
        R0(pool,1);R(7,1,buf,0,0);R(7,2,0,0,width,height);R0(7,6);
        // Immutable frame: compositor retains its own ref; no buffer reuse.
        R0(buf,0);munmap(p,size);
        while(!configured&&!closed)receive();
    }
    R0(9,0);R0(8,0);R0(7,0);R0(6,0);close(sock);return 0;
}
