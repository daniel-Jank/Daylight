#include <stdio.h>
#include <stdlib.h>
typedef unsigned int U;
typedef unsigned short W;
typedef long long I;
#include "smooth.h"
#define X 1920
#define H 1080
U canvas[X*H],cache[2][4*1024*1024];
int main(){
 for(int frame=0;frame<220;frame++){
 int phase=drift(frame*40,H);
 for(int j=0;j<X*H;j++)canvas[j]=0xfecd10;
 for(int t=0;t<2;t++){
 int ms=12*3600+26*60+4-frame/25;
 char str[24];sprintf(str,t?"%02d:%02d:%02d":"12",ms/3600,ms/60%60,ms%60);
 W s[20]={0};for(int i=0;str[i];i++)s[i]=str[i];
 int sz=H*(t?103:366)/1000,w=measure(sz,s)+padding(sz)*2,h=lineH(sz)+2*padding(sz);
 int x=(X-w)/2,y=H*(t?755:407)/1000-h/2-(phase>>8);
 U *src=cache[t];
 if(frame==0||(t&&frame%25==0))artwork(src,src+w*h,sz,s,3,0xfecd10,0,0);
 if(phase&255){shiftRows(src+w*h,src,w,h,phase&255);src+=w*h;}
 for(int i=0;i<h-1;i++)for(int j=0;j<w;j++)canvas[(i+y)*X+j+x]=src[i*w+j];
 }
 fwrite(canvas,4,X*H,stdout);
 }
}
