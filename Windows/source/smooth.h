// Rasterize each pixel row using 16 horizontal slices and fractional x coverage.
#include "digits.h"
static unsigned int coverage[8192];
static U blend(U a,U b,int k){
 U z=256-k;
 return ((((a&0xff00ff)*z+(b&0xff00ff)*k)>>8)&0xff00ff)|
        ((((a&0x00ff00)*z+(b&0x00ff00)*k)>>8)&0x00ff00);
}
static int measure(int size,const W *s){
 int units=0;while(*s){units+=*s++==58?382:1170;}
 return (units*size+731)/1462+4;
}
static int lineH(int size){return size+2*(size/32+2);}
static void render(U *out,int stride,int size,const W *s,int weight,U paper,U ink){
 int rows=lineH(size),cursor=0;
 for(int i=0;i<stride*rows;i++)out[i]=paper;
 double scale=(double)size/5848.;
 while(*s){
 int n=*s==58?10:*s-48;s++;
 int advance=n==10?382:1170;
 double center=2+(cursor*4+advance*2)*scale;
 cursor+=advance;
 if(n<0||n>10)continue;
 int g=weight*11+n;
 int lo=(int)(center-advance*2*scale),hi=(int)(center+advance*2*scale+1);
 if(lo<0)lo=0;if(hi>stride)hi=stride;
 if(hi-lo>8192)continue;
 for(int row=0;row<rows;row++){
 for(int x=0;x<hi-lo;x++)coverage[x]=0;
 for(int sample=0;sample<16;sample++){
 double y=(size+size/32+2-row-(sample+.5)/16.)/scale;
 int xs[64],count=0;
 for(int j=indexOf[g];j<indexOf[g+1];j++){
 const short *p=curves[j];
 if(y<p[1]||y>=p[5])continue;
 double b=p[3]-p[1],a=p[5]-p[3]-b,c=y-p[1],root;
 double rad=b*b+a*c;
 if(rad<0)rad=0;
 __asm__("sqrtsd %1,%0":"=x"(root):"x"(rad));
 double t=c==0?0:c/(b+root),u=1-t;
 double x=(p[0]*u*u+2*p[2]*u*t+p[4]*t*t-2340)*scale+center;
 int ix=(int)(x*256+.5)-lo*256;
 if(ix<0)ix=0;if(ix>(hi-lo)*256)ix=(hi-lo)*256;
 int k=count++;while(k&&xs[k-1]>ix){xs[k]=xs[k-1];k--;}xs[k]=ix;
 }
 for(int j=1;j<count;j+=2){
 int x=xs[j-1],end=xs[j];
 while(x<end){int z=(x|255)+1;if(z>end)z=end;
 coverage[x>>8]+=z-x;x=z;}
 }
 }
 U *dest=out+stride*row+lo;
 for(int x=0;x<hi-lo;x++){
 int k=(coverage[x]+8)/16;
 if(n==10)k=k*66/100;
 if(k)dest[x]=blend(paper,ink,k);
 }
 }
 }
}
// Work on the opacity field so colored text never acquires a white fringe.
static void blur(U *src,U *to,int w,int h,int r){
 int span=r*2+1;
 for(int y=0;y<h;y++){
 U *line=src+w*y;int sum=0;
 for(int x=0;x<r;x++)sum+=line[x];
 for(int x=0;x<w;x++){
 if(x+r<w)sum+=line[x+r];
 if(x>r)sum-=line[x-r-1];
 to[x*h+y]=(sum+r)/span;
 }}
}
static int padding(int sz){return sz*17/100+6;}
static void artwork(U *pixels,U *work,int sz,const W *s,int weight,U paper,U ink,int mode){
 int pad=padding(sz),sw=measure(sz,s),sh=lineH(sz),w=sw+pad*2,h=sh+pad*2,N=w*h;
 U *mask=work,*far=work+N,*near=work+2*N;
 render(far,sw,sz,s,weight,0,255);
 for(int i=0;i<N;i++)mask[i]=0;
 for(int y=0;y<sh;y++)for(int x=0;x<sw;x++)mask[(y+pad)*w+pad+x]=far[y*sw+x];
 if(mode==2){
 for(int i=0;i<N;i++)pixels[i]=blend(paper,ink,mask[i]+(mask[i]>>7));return;}
 int r=sz*36/1000+1,q=sz*10/1000+1;
 for(int pass=0;pass<3;pass++){
 blur(pass?far:mask,pixels,w,h,r);blur(pixels,far,h,w,r);
 blur(pass?near:mask,pixels,w,h,q);blur(pixels,near,h,w,q);
 }
 int shift=sz*48/1000+1,close=sz*13/1000+1,edge=sz/260+1;
 for(int y=0;y<h;y++){
 int depth=(y-pad)*256/sh;if(depth<0)depth=0;if(depth>256)depth=256;
 U face=depth<128?blend(ink,0xffffff,(128-depth)*22/128):blend(ink,0,(depth-128)*17/128);
 for(int x=0;x<w;x++){
 int i=y*w+x,k=mask[i],sd=y>=shift?far[i-shift*w]:0,sn=y>=close?near[i-close*w]:0;
 U under=blend(paper,0x09070d,(sd*48+sn*38)/255);
 if(k){
 int rim=(int)mask[i+edge*w]-(int)mask[i-edge*w];
 U fill=rim>0?blend(face,0xffffff,rim*37/255):blend(face,0,-rim*46/255);
 pixels[i]=blend(under,fill,k+(k>>7));
 }else pixels[i]=under;
 }}
}
// Subpixel motion between adjacent raster rows, using SSE2.
typedef unsigned short V8 __attribute__((vector_size(16)));
typedef unsigned char B8 __attribute__((vector_size(8),aligned(1),may_alias));
static void shiftRows(U *dst,U *src,int w,int h,int f){
 int N=w*(h-1),i=0;
 V8 t={f,f,f,f,f,f,f,f};
 for(;i+1<N;i+=2){
 V8 a=__builtin_convertvector(*(B8*)(src+i),V8);
 V8 b=__builtin_convertvector(*(B8*)(src+i+w),V8);
 V8 p=(a*256+(b-a)*t+128)>>8;
 *(B8*)(dst+i)=__builtin_convertvector(p,B8);
 }
 if(i<N)dst[i]=blend(src[i],src[i+w],f);
}
static int drift(I ms,int H){
 int n=ms%8800;if(n>4400)n=8800-n;
 int u=n*1024/4400;
 int a=(int)((I)u*u*(3072-2*u)/1048576)-512;
 return a*H/540;
}
