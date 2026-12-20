#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
enum {W=480,H=280};static uint8_t p[H][W][3];
static void blend(int x,int y,uint8_t r,uint8_t g,uint8_t b,double a){
    if(x<0||y<0||x>=W||y>=H)return;
    uint8_t c[]={r,g,b};if(a<0)a=0;if(a>1)a=1;
    for(int k=0;k<3;k++)p[y][x][k]=(uint8_t)lround(a*c[k]+(1-a)*p[y][x][k]);
}
static void line(int x,int y,int x1,int y1){
    int dx=abs(x1-x),sx=x<x1?1:-1,dy=-abs(y1-y),sy=y<y1?1:-1,err=dx+dy;
    for(;;){blend(x,y,48,130,220,1);if(x==x1&&y==y1)break;
        int e=2*err;if(e>=dy){err+=dy;x+=sx;}if(e<=dx){err+=dx;y+=sy;}}
}
static double sdf(double x,double y,double cx,double cy,double hx,double hy,double r){
    double qx=fabs(x-cx)-hx+r,qy=fabs(y-cy)-hy+r;
    return hypot(fmax(qx,0),fmax(qy,0))+fmin(fmax(qx,qy),0)-r;
}
static void card(int cx,int cy,int hx,int hy,int r){
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        double d=sdf(x+.5,y+.5,cx,cy+4,hx,hy,r);
        blend(x,y,0,0,0,.18*exp(-pow(fmax(d,0)/7,2)));
    }
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        double d=sdf(x+.5,y+.5,cx,cy,hx,hy,r);
        blend(x,y,255,255,255,.5-d);
    }
}
int main(void){
    for(int y=0;y<H;y++)for(int x=0;x<W;x++)blend(x,y,225,234,245,1);
    card(240,140,200,100,14);
    for(int i=0;i<5;i++)line(75,85+i*30,405,85+i*30);
    int a[]={175,150,160,110,132,95,78};
    for(int i=0;i<6;i++)line(90+i*50,a[i],90+(i+1)*50,a[i+1]);
    FILE *f=fopen("raster.ppm","wb");if(!f)return 1;
    fprintf(f,"P6\n%d %d\n255\n",W,H);int ok=fwrite(p,1,sizeof p,f)==sizeof p;
    return fclose(f)!=0||!ok;
}
