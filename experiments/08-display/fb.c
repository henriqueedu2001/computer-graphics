// Legacy framebuffer; use only on a dedicated VT/VM.
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
int main(void){
    int fd=open("/dev/fb0",O_RDWR); if(fd<0){perror("open");return 1;}
    struct fb_fix_screeninfo f; struct fb_var_screeninfo v;
    if(ioctl(fd,FBIOGET_FSCREENINFO,&f)||ioctl(fd,FBIOGET_VSCREENINFO,&v)){
        perror("ioctl");close(fd);return 1;
    }
    printf("%ux%u, pitch=%u, bpp=%u\n",v.xres,v.yres,f.line_length,v.bits_per_pixel);
    if(v.bits_per_pixel!=32||v.red.offset!=16||v.green.offset!=8||
       v.blue.offset!=0||v.red.length!=8||v.green.length!=8||v.blue.length!=8||
       v.red.msb_right||v.green.msb_right||v.blue.msb_right||v.nonstd||
       f.type!=FB_TYPE_PACKED_PIXELS||f.visual!=FB_VISUAL_TRUECOLOR){
        fprintf(stderr,"Unsupported format\n");close(fd);return 1;
    }
    uint8_t *p=mmap(NULL,f.smem_len,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    if(p==MAP_FAILED){perror("mmap");close(fd);return 1;}
    for(unsigned y=0;y<v.yres&&y<100;y++)for(unsigned x=0;x<v.xres&&x<160;x++){
        size_t i=(size_t)(y+v.yoffset)*f.line_length+4ul*(x+v.xoffset);
        uint32_t c=0x003c82f0;
        if(i+4<=f.smem_len)memcpy(p+i,&c,4);
    }
    munmap(p,f.smem_len);close(fd);return 0;
}
