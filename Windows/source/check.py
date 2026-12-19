import subprocess as sp
s={l.split()[2]:int(l.split()[0],16) for l in sp.check_output(['nm','linked']).decode().splitlines() if len(l.split())==3}
with open('test.c','w') as f:
 for k,i in s.items():
  if k in 'start c d wall form inputs dirty first autoRun button proc ed old wallProc width height'.split() or k.startswith('slot'):print('#define addr_'+k+' '+str(i),file=f)
 print(r'''
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys/mman.h>
#include <string.h>
typedef long long I;
#define WIN __attribute__((ms_abi))
typedef I(WIN *Call)(I,I,I,I);
static unsigned char *base;
static I clocksec=13300000000LL;
static int num[6]={0,0,0,4,0,0};
#define at(n) (*(I*)(base+addr_##n))
#define val(n) (*(int*)(base+addr_##n))
#define invoke(n) ((Call)(base+addr_##n))
static I WIN dpi(){return 96;}
static I WIN noop(){return 1;}
static I WIN zero(){return 0;}
static I WIN fail(){assert(0);}
static I WIN ticks(I *out){*out=clocksec*10000000;return 0;}
static I WIN quit(){exit(0);}
static I WIN metrics(int i){return i==0?1920:i==1?1080:10;}
static I WIN get(I h,unsigned short* t,int size){if(size==65){*t=0;return 0;} int i=h-10;assert(i>=0&&i<6);*t='0'+num[i];t[1]=0;return 1;}
static int next=10;
static I WIN create(){return next++;}
static int online=1,chosen=3,rx=0,ry=0,rw=1920,rh=1080,frames=0;
static I WIN monitors(I d,I r,Call cb,I data){
 cb(10,0,0,0);if(online)cb(11,0,0,0);return 1;}
static I WIN info(I h,int *p){
 assert(p[0]==104);p[1]=h==10?0:-2560;p[2]=h==10?0:-360;
 p[3]=h==10?1920:0;p[4]=1080;p[9]=h==10;
 unsigned short *name=(void*)(p+10);name[0]=h==10?'1':'2';name[1]=0;return 1;
}
static I WIN compare(unsigned short *a,unsigned short *b){return *a!=*b;}
static I WIN pick(){return chosen;}
static I WIN alloc(I p,I bytes){return (I)calloc(1,bytes);}
static I WIN release(I p){free((void*)p);return 1;}
static I WIN paint(I h,int *p){p[3]=0;p[4]=0;p[5]=rw;p[6]=rh;return 1;}
static I WIN format(unsigned short *p,unsigned short *s,unsigned short *v){
 if(s[0]=='%'&&s[1]=='s'){p[0]=v[0];p[1]=0;return 1;}
 if(s[0]=='%'&&s[1]=='d'){p[0]=49;p[1]=50;p[2]=0;return 2;}
 if(s[0]=='%'&&s[1]=='0'){for(int i=0;i<8;i++)p[i]=(i%3==2)?58:48+i;p[8]=0;return 8;}
 return 1;
}
static I WIN stretch(I dc,int x,int y,int w,int h,int a,int b,int c,int d,unsigned *bytes,unsigned *hdr){
 assert(w>0&&h>0&&c==w&&h==d&&hdr[1]==w&&hdr[2]==-h&&hdr[3]==0x200001);
 int mid=0,ink=0;
 for(int i=0;i<w*h;i++){if(bytes[i]==0)ink++;else if(bytes[i]!=0xfecd10)mid++;}
 assert(ink>40&&mid>80);frames++;return 1;
}
static int classic=0,placements=0,hidden=0,dead=0;
static I previous=0,host=100;
static I WIN prog(){return 100;}
static I WIN find(I p,I after,unsigned short *cls){
 if(cls[0]=='S')return p==(classic?200:100)?111:0;
 if(p==100&&!classic)return 123;
 if(!p&&after==200)return 201;
 return 0;
}
static I WIN enumerate(Call cb){return cb(200,0,0,0);}
static I WIN parent(){return host;}
static I WIN zorder(I h,I k){assert(k==3);return previous;}
static I WIN rect(I h,int *r){r[0]=rx;r[1]=ry;r[2]=rx+rw;r[3]=ry+rh;return 1;}
static I WIN visible(I h){return h!=at(wall)||!hidden;}
static I WIN destroy(I h){assert(h==at(wall));dead++;return 1;}
static I WIN place(I h,I after,int x,int y,int w,int z){
 if(h&&h==at(wall)){assert(after==(classic?0:111));rx=x;ry=y;rw=w;rh=z;host=classic?201:100;previous=after;placements++;hidden=0;}
 return 1;
}

static I WIN msg(){
 for(int i=0;i<7;i++)((I*)(base+addr_ed))[i]=10+i;
 at(button)=33;
 Call p=invoke(proc);
 assert(at(c)==clocksec+12*86400+44764);
 p(1,273,0,33);assert(at(c)==clocksec+4);
 clocksec+=2;p(1,275,0,0);assert(at(old)==2);
 p(1,0x8002,0,0);clocksec++;
 p(1,513,0,470*65536+160);p(1,273,0,33);assert(at(c)==clocksec+1);assert(*(int*)(base+addr_c+8)==0);
 clocksec+=3;p(1,275,0,0);assert(at(old)==0);
 val(dirty)=1;num[0]=1;num[3]=0;p(1,273,0,33);p(1,275,0,0);assert(at(old)==86400);clocksec++;p(1,275,0,0);assert(at(old)==86399);
 int count=placements;
 for(int i=0;i<4;i++)p(1,275,0,0);
 assert(placements==count);
 previous=999;
 for(int i=0;i<3;i++)p(1,275,0,0);
 assert(placements==++count&&previous==111);
 p(1,26,20,0);p(1,275,0,0);assert(placements==++count);
 classic=1;int prior=dead;
 for(int i=0;i<3;i++)p(1,275,0,0);
 assert(host==201&&previous==0&&dead==prior+1);
 hidden=1;
 for(int i=0;i<3;i++)p(1,275,0,0);
 assert(!hidden);
 prior=dead;p(1,0x8001,0,0x205);assert(dead==prior+1&&previous==0);
 puts("Placement, reorder, wallpaper refresh, host change, hidden and tray recovery passed");
 chosen=102;p(1,0x8001,0,0x205);assert(rx==-2560&&ry==-360&&rw==2560&&rh==1440);
 online=0;p(1,126,0,0);p(1,275,1,0);assert(rx==0&&rw==1920);
 online=1;p(1,126,0,0);p(1,275,1,0);assert(rx==-2560&&rw==2560);
 chosen=100;p(1,0x8001,0,0x205);assert(rx==0&&rw==1920);
 puts("Monitor pick, negative coordinates, disconnect, reconnect and follow primary passed");
 *(int*)(base+addr_c+8)=24;*(int*)(base+addr_c+12)=8;
 invoke(wallProc)(at(wall),15,0,0);
 p(1,275,2,0);invoke(wallProc)(at(wall),15,0,0);assert(frames==4);
 puts("Full paint, antialiasing, fractional motion passed");
 puts("PE simulation passed");return 0;}
int main(){
 FILE *f=fopen("Daylight.exe","rb");assert(f);
 base=mmap(0,524288,7,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 fseek(f,64+24+240,0);
 for(int i=0;i<3;i++){int sec[10];fread(sec,4,10,f);long n=ftell(f);fseek(f,sec[5],0);fread(base+sec[3],1,sec[4],f);fseek(f,n,0);}
''',file=f)
 m={'EnumDisplayMonitors':'monitors','EnumDisplayDevicesW':'zero','GetMonitorInfoW':'info','lstrcmpiW':'compare','BeginPaint':'paint','VirtualAlloc':'alloc','VirtualFree':'release','StretchDIBits':'stretch','wsprintfW':'format','FindWindowW':'prog','FindWindowExW':'find','EnumWindows':'enumerate','GetParent':'parent','GetWindow':'zorder','GetWindowRect':'rect','IsWindowVisible':'visible','DestroyWindow':'destroy','SetWindowPos':'place','TrackPopupMenu':'pick','GetDeviceCaps':'dpi','GetMessageW':'msg','GetLastError':'zero','GetSystemTimeAsFileTime':'ticks','GetSystemMetrics':'metrics','GetWindowTextW':'get','CreateWindowExW':'create','ExitProcess':'quit','RegSetKeyValueW':'zero','RegDeleteKeyValueW':'zero','MessageBoxW':'fail'}
 for k in s:
  if k.startswith('slot'):print('at('+k+')=(I)'+m.get(k[4:],'noop')+';',file=f)
 print('invoke(start)(0,0,0,0);}',file=f)
sp.check_call('gcc test.c -o test && ./test',shell=True)
