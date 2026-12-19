// Daylight / x64 Win32. All imported handles and message parameters are pointer-sized.
typedef long long I;
typedef unsigned int U;
typedef unsigned short W;
typedef struct {int x,y,r,b;} Rect;
typedef struct {W y,m,dow,d,h,n,s,ms;} Date;
#define api(name) extern I name()
#define num(name) extern int name()
api(GetModuleHandleW);num(GetModuleFileNameW);api(CreateMutexW);num(GetLastError);api(GetCommandLineW);api(GetLocalTime);api(GetSystemTimeAsFileTime);num(TzSpecificLocalTimeToSystemTime);num(SystemTimeToFileTime);num(FileTimeToSystemTime);num(SystemTimeToTzSpecificLocalTime);api(ExitProcess);
api(CreateWindowExW);api(FindWindowW);api(FindWindowExW);api(SendMessageTimeoutW);api(SendMessageW);api(PostMessageW);api(SetWindowPos);api(ShowWindow);api(RegisterClassW);api(LoadCursorW);api(LoadIconW);api(SetProcessDPIAware);api(GetDC);api(ReleaseDC);api(SetTimer);api(DefWindowProcW);api(TranslateMessage);api(DispatchMessageW);num(GetMessageW);api(BeginPaint);api(EndPaint);api(InvalidateRect);api(FillRect);api(DrawTextW);api(SetWindowTextW);num(GetWindowTextW);api(SetForegroundWindow);api(MessageBoxW);api(GetClientRect);num(GetSystemMetrics);api(EnumWindows);api(RegisterWindowMessageW);api(CreatePopupMenu);api(AppendMenuW);api(GetCursorPos);num(TrackPopupMenu);api(DestroyMenu);api(PostQuitMessage);api(wsprintfW);api(GetWindowLongW);num(IsWindow);api(MapWindowPoints);api(SetFocus);
api(CreateSolidBrush);api(CreateFontW);api(SelectObject);api(DeleteObject);api(SetTextColor);api(SetBkMode);num(GetDeviceCaps);api(CreateCompatibleDC);api(CreateCompatibleBitmap);api(BitBlt);api(DeleteDC);
api(Shell_NotifyIconW);num(RegSetKeyValueW);num(RegGetValueW);num(RegDeleteKeyValueW);num(RegCreateKeyW);api(RegCloseKey);
#define HK ((I)-2147483647)
#define RUN L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define APP L"DaylightTimer"
#define CAP L"日序 · 桌面倒计时 1.2"
#define RGB(c) ((((c)&255)<<16)|((c)&65280)|(((c)>>16)&255))
static const U bg[]={0xFAF3E9,0xA8703F,0x5C614D,0x1387C0,0xFAEDD1,0xF4520D,0x7953B1,0xFFC209,0xDEDEDE,0xF1E6D8,0xAA2B3A,0x28314E,0xF1ECE0,0x117C0D,0xFAC75E,0xD3F2DE,0x99C39E,0x506850,0x063C85,0xF7C3D9,0xBB5799,0xA1FEEF,0x658AE4,0x28314E,0xFECD10};
static const U fg[]={0xffffff,0x5C614D,0x1387C0,0x7953B1,0x28314E,0x117C0D,0x506850,0xBB5799,0,0x6424BB,0xFFD43B,0xAA2B3A,0x2463EB};
static const int rec[]={24,8,0,1,15,6,11,0}, weights[]={300,400,600,700,900};
typedef struct {I end;int b,f,w,mode;W title[65];W effect;} Config;
static Config c,d;
static I inst,form,wall,parent,ed[8],font,check,button,notify,old=-1;
static int width,height,dpi,autoRun,first,dirty,setting,attempts;
static W buf[1024],cmd[1024];
static struct {U size;I hwnd;U id,flags,msg;I icon;W tip[128];char extra[640];} tray;
static int px(int x){return (x*dpi+48)/96;}
static I now(){I t;GetSystemTimeAsFileTime(&t);return t/10000000;}
static I left(){I n=c.end-now();return n>0?n:0;}
static I face(int size,int weight,int digits){
 return CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,4,0,digits?(weight==900?L"Arial Black":weight==300?L"Segoe UI Light":weight==600?L"Segoe UI Semibold":L"Arial"):L"Microsoft YaHei UI");
}
static void box(I dc,int x,int y,int w,int h,U color){
 Rect r={x,y,x+w,y+h};I br=CreateSolidBrush(RGB(color));FillRect(dc,&r,br);DeleteObject(br);
}
static void label(I dc,W *str,int x,int y,int w,int h,int size,int weight,U color,int flags,int digit){
 I f=face(size,weight,digit),o=SelectObject(dc,f);
 SetBkMode(dc,1);SetTextColor(dc,RGB(color));Rect r={x,y,x+w,y+h};
 DrawTextW(dc,str,-1,&r,0x8824|flags);SelectObject(dc,o);DeleteObject(f);
}
static int small(int a,int b){return a<b?a:b;}
#include "effect.h"
#include "monitors.h"
static I wallProc(I h,U m,I a,I b){
 if(m==0x82&&h==wall)wall=0;
 if(m==0x84)return -1;
 if(m==0x14)return 1;
 if(m==15){
 struct {I dc;int erase;Rect r;char rest[64];} p;
 I target=BeginPaint(h,&p);Rect r=p.r;
 int x=r.x,y=r.y,w=r.r-x,z=r.b-y;
 if(w>0&&z>0){
 I dc=CreateCompatibleDC(target),bm=CreateCompatibleBitmap(target,w,z),o=SelectObject(dc,bm);
 extern I SetViewportOrgEx();
 SetViewportOrgEx(dc,-x,-y,0);draw(dc,r);BitBlt(target,x,y,w,z,dc,x,y,0xCC0020);
 SelectObject(dc,o);DeleteObject(bm);DeleteDC(dc);}
 EndPaint(h,&p);return 0;}
 return DefWindowProcW(h,m,a,b);
}
api(GetParent);api(GetWindow);num(IsWindowVisible);num(DestroyWindow);
num(SetLayeredWindowAttributes);num(GetWindowRect);
static I iconHost,iconView,anchor;
static int layered,busy,refresh,interval;
static int search(I h,I unused){
 I view=FindWindowExW(h,0,L"SHELLDLL_DefView",0);
 if(!view)return 1;
 iconHost=h;iconView=view;return 0;
}
static int locate(I prog){
 iconHost=iconView=0;
 if(search(prog,0))EnumWindows(search,0);
 if(!iconHost)return 0;
 // New Explorer: wallpaper and icons share the same parent.
 I child=FindWindowExW(iconHost,0,L"WorkerW",0);
 if(child || (iconHost==prog && (GetWindowLongW(prog,-20)&0x200000))){
 parent=iconHost;anchor=iconView;return 1;
 }
 // Classic Explorer: use the highest visible wallpaper host below icons.
 I p=iconHost;
 for(int i=0;i<32;i++){
 I q=FindWindowExW(0,p,L"WorkerW",0);
 if(!q||q==p)break;
 p=q;
 if(IsWindowVisible(p)&&!FindWindowExW(p,0,L"SHELLDLL_DefView",0)){
 parent=p;anchor=0;return 1;
 }}
 parent=iconHost;anchor=iconView;return 1;
}
static int mount(int force){
 I prog=FindWindowW(L"Progman",0),result;
 if(!prog)return 0;
 if(force>1){
 SendMessageTimeoutW(prog,0x52c,13,0,2,300,&result);
 SendMessageTimeoutW(prog,0x52c,13,1,2,300,&result);
 }
 if(!locate(prog))return 0;
 if(force>1&&anchor&&!FindWindowExW(iconHost,0,L"WorkerW",0)&&!(GetWindowLongW(iconHost,-20)&0x200000)){
 SendMessageTimeoutW(prog,0x52c,0,0,2,300,&result);
 if(!locate(prog))return 0;
 }
 int layer=anchor!=0;
 Rect scr=targetRect();int x=scr.r-scr.x,y=scr.b-scr.y;
 Rect pos=scr,r={0};MapWindowPoints(0,parent,&pos,1);
 if(wall&&(!IsWindow(wall)||GetParent(wall)!=parent||layered!=layer||force==3)){
 if(IsWindow(wall))DestroyWindow(wall);
 wall=0;}
 if(!wall){
 wall=CreateWindowExW(0x08000020|(layer?0x80000:0),L"DaylightSurface",0,0x40000000,pos.x,pos.y,x,y,parent,0,inst,0);
 if(!wall)return 0;
 layered=layer;
 if(layer&&!SetLayeredWindowAttributes(wall,0,255,2)){DestroyWindow(wall);wall=0;return 0;}
 }else if(!force&&GetWindow(wall,3)==anchor&&IsWindowVisible(wall)&&GetWindowRect(wall,&r)&&r.x==scr.x&&r.y==scr.y&&r.r==scr.r&&r.b==scr.b)return 1;
 width=x;height=y;
 // HWND_TOP only within the wallpaper host. Never cover ordinary apps.
 if(!SetWindowPos(wall,anchor,pos.x,pos.y,width,height,0x50))return 0;
 InvalidateRect(wall,0,0);
 return IsWindowVisible(wall);
}
static int attach(int force){
 if(busy)return 0;
 busy=1;int ok=mount(force);busy=0;
 if(ok)attempts=0;else attempts++;
 return ok;
}
static void caption(I dc,W *s,int x,int y,int w,int h,int size,int bold,U color,int align){
 label(dc,s,px(x),px(y),px(w),px(h),px(size),bold,color,align,0);
}
static W *weightName(int i){return i==0?L"细体":i==1?L"常规":i==2?L"中粗":i==3?L"粗体":L"特粗";}
static void swatch(I dc,int x,int y,int w,int h,U color,int selected){
 if(selected)box(dc,px(x-3),px(y-3),px(w+6),px(h+6),0x232323);
 box(dc,px(x-1),px(y-1),px(w+2),px(h+2),0xdddddd);
 box(dc,px(x),px(y),px(w),px(h),color);
}
static void sample(I dc,int mid,int cy,int size,W *s,U paper,U ink){
 int w=measure(size,s)+2*padding(size),h=lineH(size)+2*padding(size);
 U *bits=(U*)VirtualAlloc(0,(I)w*h*16,0x3000,4);
 if(!bits)return;
 artwork(bits,bits+w*h,size,s,d.w,paper,ink,d.effect);
 U info[10]={40,w,-h,0x200001,0,0,0,0,0,0};
 StretchDIBits(dc,mid-w/2,cy-h/2,w,h,0,0,w,h,bits,info,0,0x00cc0020);
 VirtualFree(bits,0,0x8000);
}
static void paint(I dc){
 caption(dc,L"数字效果",24,12,99,38,14,500,0,0);
 for(int i=0;i<3;i++){
 int x=126+127*i;
 box(dc,px(x),px(15),px(122),px(32),d.effect==i?0x222222:0xeeeeee);
 caption(dc,i==0?L"光影浮动":i==1?L"静态光影":L"纯平",x,15,122,32,14,500,d.effect==i?0xffffff:0,1);}
 caption(dc,L"显示屏幕",24,546,100,32,14,500,0,0);
 caption(dc,L"底部文字",24,58,100,30,14,500,0,0);
 for(int i=0;i<2;i++){
 int x=24+i*243;U col=d.mode==i?0x222222:0xeeeeee;
 box(dc,px(x),px(102),px(237),px(32),col);
 caption(dc,i?L"倒计时长":L"目标日期",x,102,237,32,14,500,d.mode==i?0xffffff:0,1);}
 for(int i=0;i<(d.mode?4:6);i++){
 int pos=d.mode?24+120*i:i==0?24:124+(i-1)*70+(i>=3?30:0);
 W one[]={d.mode?L"天时分秒"[i]:L"年月日时分秒"[i],0};
 caption(dc,one,pos,139,d.mode?108:i?60:90,22,13,400,0x525252,1);}
 caption(dc,L"字体粗细",24,210,100,32,14,500,0,0);
 for(int i=0;i<5;i++){
 int x=126+i*76;box(dc,px(x),px(210),px(72),px(32),d.w==i?0x222222:0xeeeeee);
 caption(dc,weightName(i),x,210,72,32,14,weights[i],d.w==i?0xffffff:0,1);}
 wsprintfW(buf,L"背景色    #%06X",bg[d.b]);caption(dc,buf,24,251,360,28,14,500,0,0);
 for(int i=0;i<25;i++)swatch(dc,24+i%13*37,285+i/13*36,29,26,bg[i],d.b==i);
 wsprintfW(buf,L"文字色    #%06X",fg[d.f]);caption(dc,buf,24,355,360,27,14,500,0,0);
 for(int i=0;i<13;i++)swatch(dc,24+i*37,388,29,26,fg[i],d.f==i);
 caption(dc,L"推荐搭配",24,426,160,30,14,500,0,0);
 for(int i=0;i<4;i++){
 int x=24+i*121,j=rec[i*2],k=rec[i*2+1];
 swatch(dc,x,462,112,70,bg[j],d.b==j&&d.f==k);
 extern I SaveDC(),IntersectClipRect(),RestoreDC();int level=SaveDC(dc);IntersectClipRect(dc,px(x),px(462),px(x+112),px(532));
 sample(dc,px(x+56),px(484),px(23),L"12",bg[j],fg[k]);
 sample(dc,px(x+56),px(512),px(10),L"12:26:04",bg[j],fg[k]);RestoreDC(dc,level);}
}
static void inputs(){
 setting=1;
 I t=left(),ft=c.end*10000000;Date utc,local;
 FileTimeToSystemTime(&ft,&utc);SystemTimeToTzSpecificLocalTime(0,&utc,&local);
 int values[]={local.y,local.m,local.d,local.h,local.n,local.s};
 if(d.mode){values[0]=t/86400;values[1]=t/3600%24;values[2]=t/60%60;values[3]=t%60;}
 for(int i=0;i<6;i++){
 int x=d.mode?24+120*i:i==0?24:124+(i-1)*70+(i>=3?30:0);
 SetWindowPos(ed[i],0,px(x),px(164),px(d.mode?108:i?60:90),px(30),4);
 wsprintfW(buf,L"%02d",values[i]);SetWindowTextW(ed[i],buf);ShowWindow(ed[i],!d.mode||i<4?5:0);}
 setting=0;
}
static void openForm(){
 d=c;pending=preferred;listScreens();SetWindowTextW(ed[6],d.title);inputs();dirty=first;
 SendMessageW(check,241,autoRun,0);InvalidateRect(form,0,1);ShowWindow(form,5);SetForegroundWindow(form);
}
static void error(W *msg){MessageBoxW(form,msg,CAP,48);}
static void save(){
 int v[6]={0};
 if(dirty){
 for(int i=0;i<(d.mode?4:6);i++){
 int n=GetWindowTextW(ed[i],buf,32);if(n<1||n>5)goto invalid;
 for(int j=0;j<n;j++){if(buf[j]<48||buf[j]>57)goto invalid;v[i]=v[i]*10+buf[j]-48;}}
 if(d.mode){
 if(v[0]>9999||v[1]>23||v[2]>59||v[3]>59)goto invalid;
 d.end=now()+v[0]*86400+v[1]*3600+v[2]*60+v[3];}
 else {
 if(v[0]<1601||v[0]>9999||v[1]>12||v[2]>31||v[3]>23||v[4]>59||v[5]>59)goto invalid;
 Date date={v[0],v[1],0,v[2],v[3],v[4],v[5],0},utc,back;I ft;
 if(!SystemTimeToFileTime(&date,&ft)||!TzSpecificLocalTimeToSystemTime(0,&date,&utc)||!SystemTimeToFileTime(&utc,&ft)||!SystemTimeToTzSpecificLocalTime(0,&utc,&back)||back.h!=date.h)goto invalid;
 d.end=ft/10000000;}
 if(d.end<=now()){error(L"请选择未来的日期，或输入大于零的时长。");return;}}
 if(bg[d.b]==fg[d.f]){error(L"背景和文字不能同色。");return;}
 GetWindowTextW(ed[6],d.title,65);
 int start=SendMessageW(check,240,0,0)==1;
 int err=start?RegSetKeyValueW(HK,RUN,APP,1,cmd,2*(wsprintfW(buf,L"%s",cmd)+1)):RegDeleteKeyValueW(HK,RUN,APP);
 if(err&&!(err==2&&!start)){error(L"无法更改登录启动设置。");return;}
 if(RegSetKeyValueW(HK,L"Software\\DaylightTimer",L"clock",3,&d,sizeof d)){error(L"无法保存设置。");return;}
 if(!storeChoice(&pending))return;first=0;autoRun=start;c=d;changeMotion();ShowWindow(form,0);attach(1);return;
 invalid:error(L"请检查日期和时长。天数 0–9999，小时 0–23，分秒 0–59。");
}
static I proc(I h,U m,I a,I b){
 if(m==notify&&notify){Shell_NotifyIconW(0,&tray);scan=1;refresh=2;return 0;}
 if(m==16){ShowWindow(h,0);return 0;}
 if(m==2){PostQuitMessage(0);return 0;}
 if(m==0x7e||m==0x1a||m==0x31a||m==0x218){scan=1;refresh=1;return DefWindowProcW(h,m,a,b);}
 if(m==0x8001||m==0x8002){
 if(m==0x8002||b==0x202)openForm();
 if(b==0x205){I menu=CreatePopupMenu();AppendMenuW(menu,0,1,L"倒计时设置…");AppendMenuW(menu,0x800,0,0);screenItems(menu,&preferred);AppendMenuW(menu,0x800,0,0);AppendMenuW(menu,0,3,L"强制重新覆盖");AppendMenuW(menu,0,2,L"退出日序");Rect p;GetCursorPos(&p);SetForegroundWindow(h);
 int id=TrackPopupMenu(menu,258,p.x,p.y,0,h,0);DestroyMenu(menu);if(id>=100){chooseScreen(id);if(storeChoice(&pending))attach(1);}if(id==1)openForm();if(id==3&&!attach(3))error(L"桌面尚未就绪，日序将自动重试。");if(id==2)PostQuitMessage(0);}
 return 0;}
 if(m==275&&a==2){
 if(!c.effect&&wall&&IsWindowVisible(wall)){
 int next=drift(GetTickCount64(),height);
 if(next!=phase){
 phase=next;int maxw=lines[0].w>lines[1].w?lines[0].w:lines[1].w;
 int edge=small((width-maxw)/2-4,width/3);if(edge<0)edge=0;
 Rect region={edge,height*13/100,width-edge,height*86/100};
 InvalidateRect(wall,&region,0);
 }}
 return 0;
 }
 if(m==275){
 int force=refresh;refresh=0;
 if(force||++interval>=3||(!wall&&!attempts)){
 interval=0;
 if(!wall||attempts)force=2;
 attach(force);
 }
 I n=left();if(n!=old&&IsWindow(wall)){
 Rect r={0,height*67/100,width,height*87/100};InvalidateRect(wall,n/86400!=old/86400?0:&r,0);old=n;}return 0;}
 if(m==273){if(b==screenButton&&b&&(a>>16)==0){
 Rect rc;GetWindowRect(screenButton,&rc);I menu=CreatePopupMenu();screenItems(menu,&pending);
 int id=TrackPopupMenu(menu,258,rc.x,rc.b,0,form,0);DestroyMenu(menu);chooseScreen(id);return 0;}
 if(b==button&&(a>>16)==0)save();else if(!setting&&(a>>16)==768&&b!=ed[6])dirty=1;return 0;}
 if(m==513){
 int x=( (b&65535)*96/dpi),y=((b>>16)&65535)*96/dpi;
 if(x<24||x>504)return 0;
 if(y>=15&&y<47&&x>=126)d.effect=(x-126)/127;
 if(y>=102&&y<134&&d.mode!=(x>=267)){d.mode=!d.mode;inputs();dirty=1;}
 if(y>=210&&y<242&&x>=126)d.w=small(4,(x-126)/76);
 int k=(x-24)/37;
 if(y>=285&&y<347&&(y-285)%36<27&&k+13*((y-285)/36)<25)d.b=k+13*((y-285)/36);
 if(y>=388&&y<=414)d.f=k;
 if(y>=462&&y<532){k=(x-24)/121;d.b=rec[2*k];d.f=rec[2*k+1];}
 InvalidateRect(h,0,1);return 0;}
 if(m==15){char p[128];I dc=BeginPaint(h,p);paint(dc);EndPaint(h,p);return 0;}
 return DefWindowProcW(h,m,a,b);
}
static I control(W* cls,W *s,int x,int y,int w,int style,int ex){
 I h=CreateWindowExW(ex,cls,s,0x50010000|style,px(x),px(y),px(w),px(32),form,0,inst,0);
 SendMessageW(h,48,font,1);return h;
}
void start(){
 SetProcessDPIAware();inst=GetModuleHandleW(0);
 CreateMutexW(0,0,L"Local\\DaylightTimerSession");
 if(GetLastError()==183){I other=FindWindowW(APP,0);if(other)PostMessageW(other,0x8002,0,0);ExitProcess(0);}
 I dc=GetDC(0);dpi=small(GetDeviceCaps(dc,88),small(GetSystemMetrics(1)*96/720,GetSystemMetrics(0)*96/560));ReleaseDC(0,dc);
 I key;RegCreateKeyW(HK,L"Software\\DaylightTimer",&key);RegCloseKey(key);
 U sz=sizeof c;
 first=RegGetValueW(HK,L"Software\\DaylightTimer",L"clock",8,0,&c,&sz)||sz!=sizeof c||(U)c.b>=25||(U)c.f>=13||(U)c.w>=5||(U)c.mode>1;
 if(first){c.b=24;c.f=8;c.w=3;c.mode=1;c.end=now()+12*86400+44764;wsprintfW(c.title,L"距离上线");}
 if(first||c.effect>2)c.effect=0;
 sz=sizeof preferred;if(RegGetValueW(HK,PREF,L"screen",8,0,&preferred,&sz)||sz!=sizeof preferred)preferred.name[0]=0;
 preferred.name[31]=preferred.uid[127]=0;pending=preferred;
 sz=sizeof buf;autoRun=first||!RegGetValueW(HK,RUN,APP,2,0,buf,&sz);
 GetModuleFileNameW(0,buf,960);wsprintfW(cmd,L"\"%s\" /login",buf);
 struct {U style;I fn;int a,b;I in,icon,cursor,brush;W *menu,*name;} cls={3,(I)proc,0,0,inst,LoadIconW(0,32512),LoadCursorW(0,32512),6,0,APP};
 RegisterClassW(&cls);cls.name=L"DaylightSurface";cls.fn=(I)wallProc;cls.brush=0;RegisterClassW(&cls);
 int w=px(528)+2*GetSystemMetrics(7),h=px(634)+GetSystemMetrics(4)+2*GetSystemMetrics(8);
 form=CreateWindowExW(0,APP,CAP,0xca0000,(GetSystemMetrics(0)-w)/2,(GetSystemMetrics(1)-h)/2,w,h,0,0,inst,0);
 font=face(px(15),400,0);
 for(int i=0;i<7;i++){ed[i]=control(L"EDIT",L"",120,57,380,i==6?128:8193,512);SendMessageW(ed[i],197,i==6?64:5,0);}
 screenButton=control(L"BUTTON",L"跟随系统主屏",124,546,378,0,0);
 check=control(L"BUTTON",L"登录后自动启动",24,590,260,3,0);
 button=control(L"BUTTON",L"保存并应用",358,590,142,1,0);
 tray.size=976;tray.hwnd=form;tray.id=1;tray.flags=7;tray.msg=0x8001;extern I CreateIcon();
 unsigned short mask[16],ink[16];
 for(int y=0;y<16;y++){
 mask[y]=65535;ink[y]=0;
 for(int x=0;x<16;x++){
 int q=(2*x-15)*(2*x-15)+(2*y-15)*(2*y-15);
 U bit=1<<((15-x)^8);
 if(q<244){mask[y]&=~bit;if(q<192&&!(x==7&&y>=3&&y<=8)&&!(y==8&&x>=7&&x<=12))ink[y]|=bit;}
 }}
 tray.icon=CreateIcon(inst,16,16,1,1,mask,ink);if(!tray.icon)tray.icon=LoadIconW(0,32516);wsprintfW(tray.tip,CAP);
 notify=RegisterWindowMessageW(L"TaskbarCreated");Shell_NotifyIconW(0,&tray);
 changeMotion();attach(2);SetTimer(form,1,1000,0);if(first)openForm();
 char msg[64];while(GetMessageW(msg,0,0,0)>0){TranslateMessage(msg);DispatchMessageW(msg);}
 Shell_NotifyIconW(2,&tray);if(wall)DestroyWindow(wall);ExitProcess(0);
}
