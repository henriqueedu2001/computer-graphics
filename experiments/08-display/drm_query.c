// No libdrm link: only Linux UAPI headers (libdrm-dev on Ubuntu).
#include <drm.h>
#include <drm_mode.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
int main(int argc,char **argv){
    int fd=open(argc>1?argv[1]:"/dev/dri/card0",O_RDWR|O_CLOEXEC);
    if(fd<0){perror("open");return 1;}
    struct drm_get_cap c={.capability=DRM_CAP_DUMB_BUFFER};
    if(ioctl(fd,DRM_IOCTL_GET_CAP,&c)<0){perror("GET_CAP");close(fd);return 1;}
    printf("dumb buffers: %llu\n",(unsigned long long)c.value);
    struct drm_mode_card_res r={0};
    if(ioctl(fd,DRM_IOCTL_MODE_GETRESOURCES,&r)<0){perror("GETRESOURCES");close(fd);return 1;}
    printf("CRTCs=%u connectors=%u encoders=%u\n",r.count_crtcs,r.count_connectors,r.count_encoders);
    close(fd);return 0;
}
