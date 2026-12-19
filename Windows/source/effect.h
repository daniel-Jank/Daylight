#include "smooth.h"
api(VirtualAlloc);api(VirtualFree);api(StretchDIBits);api(GetTickCount64);api(KillTimer);
typedef struct {int w,h,size,b,f,mode,weight;I value;U *pixels;} Line;
static Line lines[2];
static int phase;
static void changeMotion(){
 KillTimer(form,2);phase=0;
 if(!c.effect)SetTimer(form,2,40,0);
}
static void drawLine(I dc,Rect clip,int clock,I value,W *s,int count){
 Line *l=&lines[clock];
 int size=small(height*(clock?103:366)/1000,(width-8)*1462/(clock?7784:1170*count));
 if(size<2)return;
 int w=measure(size,s)+padding(size)*2,h=lineH(size)+padding(size)*2;
 int x=(width-w)/2,y=height*(clock?755:407)/1000-h/2;
 int shift=phase>>8,frac=phase&255;
 y-=shift;
 if(y>=clip.b||y+h<=clip.y)return;
 if(!l->pixels||w!=l->w||h!=l->h||l->size!=size){
 if(l->pixels)VirtualFree(l->pixels,0,0x8000);
 l->pixels=(U*)VirtualAlloc(0,(I)w*h*16,0x3000,4);
 l->w=w;l->h=h;l->size=size;l->value=-1;
 }
 if(!l->pixels){label(dc,s,0,y,width,h,size*13/10,weights[c.w],fg[c.f],1,1);return;}
 if(l->value!=value||l->b!=c.b||l->f!=c.f||l->mode!=c.effect||l->weight!=c.w){
 l->value=value;l->b=c.b;l->f=c.f;l->mode=c.effect;l->weight=c.w;
 artwork(l->pixels,l->pixels+w*h,size,s,c.w,bg[c.b],fg[c.f],c.effect);
 }
 U *src=l->pixels;
 if(frac){shiftRows(src+w*h,src,w,h,frac);src+=w*h;}
 U info[10]={40,w,1-h,0x200001,0,0,0,0,0,0};
 StretchDIBits(dc,x,y,w,h-1,0,0,w,h-1,src,info,0,0x00cc0020);
}
static void draw(I dc,Rect r){
 box(dc,r.x,r.y,r.r-r.x,r.b-r.y,bg[c.b]);
 I t=left();int days=t/86400;
 int len=wsprintfW(buf,L"%d",days);
 drawLine(dc,r,0,days,buf,len);
 wsprintfW(buf,L"%02d:%02d:%02d",(int)(t/3600%24),(int)(t/60%60),(int)(t%60));
 drawLine(dc,r,1,t%86400,buf,8);
 if(r.b>height*89/100)label(dc,c.title,width/20,height*89/100,width*9/10,height*7/100,small(height/43,width/22),400,blend(bg[c.b],fg[c.f],205),1,0);
}
