#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
enum { W=320,H=200 };
static uint8_t pixels[H][W][3];
void put_pixel(int x,int y,uint8_t r,uint8_t g,uint8_t b){
    if(x<0||y<0||x>=W||y>=H)return;
    pixels[y][x][0]=r; pixels[y][x][1]=g; pixels[y][x][2]=b;
}
int main(void){
    for(int y=0;y<H;y++)for(int x=0;x<W;x++)
        put_pixel(x,y,20+x*100/W,30+y*90/H,90);
    for(int y=65;y<135;y++)for(int x=80;x<240;x++)
        put_pixel(x,y,60,130,240);
    FILE *f=fopen("pixels.ppm","wb"); if(!f)return 1;
    fprintf(f,"P6\n%d %d\n255\n",W,H);
    int ok=fwrite(pixels,1,sizeof pixels,f)==sizeof pixels;
    return fclose(f)!=0||!ok;
}
