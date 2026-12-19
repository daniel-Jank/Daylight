#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
typedef unsigned int U;
typedef unsigned short W;
typedef long long I;
#include "smooth.h"
static U canvas[2160*4096];
int main(int argc,char **argv){
 int X=atoi(argv[1]),H=atoi(argv[2]),mode=atoi(argv[3]),weight=atoi(argv[4]);
 int bg=0xfecd10,fg=0;if(argc>=7){bg=strtol(argv[5],0,16);fg=strtol(argv[6],0,16);}
 for(int i=0;i<X*H;i++)canvas[i]=bg;
 for(int t=0;t<2;t++){
 W s[20]={0};char *str=t?"12:26:04":"12";if(argc>7)str=argv[7+t];
 int len=0;while(str[len]){s[len]=str[len];len++;}
 int sz=H*(t?103:366)/1000,limit=(X-8)*1462/(t?7784:1170*len);
 if(sz>limit)sz=limit;
 int w=measure(sz,s)+2*padding(sz),h=lineH(sz)+2*padding(sz);
 U *out=calloc(4*w*h,4);
 artwork(out,out+w*h,sz,s,weight,bg,fg,mode);
 U *img=out;
 if(mode==0){shiftRows(out+w*h,out,w,h,127);img+=w*h;}
 int x0=(X-w)/2,y0=H*(t?755:407)/1000-h/2;
 for(int y=0;y<h-1;y++)for(int x=0;x<w;x++)if(x+x0>=0&&x+x0<X&&y+y0>=0&&y+y0<H)canvas[(y+y0)*X+x+x0]=img[y*w+x];
 free(out);
 }
 printf("P6\n%d %d\n255\n",X,H);
 for(int i=0;i<X*H;i++){putchar(canvas[i]>>16);putchar(canvas[i]>>8);putchar(canvas[i]);}
}
