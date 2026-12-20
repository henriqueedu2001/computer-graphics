// Legacy modeset lab. Dedicated VT/VM, compatible card, DRM master required.
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm.h>
#include <drm_mode.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
    if(argc!=2){fprintf(stderr,"usage: %s /dev/dri/cardN\n",argv[0]);return 1;}
    int fd=open(argv[1],O_RDWR|O_CLOEXEC),rc=1;
    if(fd<0){perror("open");return 1;}
    drmModeRes *r=NULL; drmModeConnector *c=NULL;
    drmModeEncoder *e=NULL; drmModeCrtc *old=NULL;
    struct drm_mode_create_dumb d={0}; uint32_t fb=0;
    void *p=MAP_FAILED; int changed=0;
    if(!drmIsMaster(fd)){fprintf(stderr,"DRM master required\n");goto out;}
    r=drmModeGetResources(fd);if(!r)goto out;
    // Keep lab conservative: only one connected connector with active CRTC.
    for(int i=0;i<r->count_connectors;i++){
        drmModeConnector *q=drmModeGetConnector(fd,r->connectors[i]);
        if(!q)continue;
        if(q->connection==DRM_MODE_CONNECTED){
            if(c){drmModeFreeConnector(q);fprintf(stderr,"Use single output\n");goto out;}
            c=q;
        }else drmModeFreeConnector(q);
    }
    if(!c||!c->encoder_id)goto out;
    e=drmModeGetEncoder(fd,c->encoder_id);if(!e||!e->crtc_id)goto out;
    old=drmModeGetCrtc(fd,e->crtc_id);if(!old||!old->mode_valid||!old->buffer_id)goto out;
    d.width=old->mode.hdisplay;d.height=old->mode.vdisplay;d.bpp=32;
    if(ioctl(fd,DRM_IOCTL_MODE_CREATE_DUMB,&d)<0)goto out;
    if(drmModeAddFB(fd,d.width,d.height,24,32,d.pitch,d.handle,&fb))goto out;
    struct drm_mode_map_dumb m={.handle=d.handle};
    if(ioctl(fd,DRM_IOCTL_MODE_MAP_DUMB,&m)<0)goto out;
    p=mmap(NULL,d.size,PROT_READ|PROT_WRITE,MAP_SHARED,fd,m.offset);
    if(p==MAP_FAILED)goto out;
    for(uint32_t y=0;y<d.height;y++)for(uint32_t x=0;x<d.width;x++){
        uint32_t color=(x>d.width/4&&x<3*d.width/4&&y>d.height/4&&y<3*d.height/4)?0x003c82f0:0x00152238;
        memcpy((char*)p+(size_t)y*d.pitch+x*4,&color,4);
    }
    if(drmModeSetCrtc(fd,old->crtc_id,fb,0,0,&c->connector_id,1,&old->mode))goto out;
    changed=1;sleep(3);rc=0;
out:
    if(changed&&drmModeSetCrtc(fd,old->crtc_id,old->buffer_id,old->x,old->y,&c->connector_id,1,&old->mode)){
        perror("restore CRTC");rc=1;
    }
    if(p!=MAP_FAILED)munmap(p,d.size);
    if(fb)drmModeRmFB(fd,fb);
    if(d.handle){struct drm_mode_destroy_dumb z={.handle=d.handle};ioctl(fd,DRM_IOCTL_MODE_DESTROY_DUMB,&z);}
    if(old)drmModeFreeCrtc(old);if(e)drmModeFreeEncoder(e);
    if(c)drmModeFreeConnector(c);if(r)drmModeFreeResources(r);
    close(fd);if(rc)fprintf(stderr,"KMS lab failed or unsupported setup\n");return rc;
}
