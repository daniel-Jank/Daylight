num(EnumDisplayMonitors);num(GetMonitorInfoW);num(EnumDisplayDevicesW);num(lstrcmpiW);
#define PREF L"Software\\DaylightTimer"
typedef struct {W name[32],uid[128];} Choice;
typedef struct {U cb;Rect rect,work;U flags;W name[32];} Monitor;
typedef struct {U cb;W name[32],text[128];U flags;W uid[128],key[128];} Device;
typedef struct {Choice choice;Rect rect;int primary;W label[112];} Screen;
static Screen screens[16];
static Choice preferred,pending;
static int total,primary,scan=1;
static I screenButton;
static int collect(I handle,I dc,Rect *rect,I data){
 Monitor m={0};m.cb=sizeof m;
 if(!GetMonitorInfoW(handle,&m)||m.rect.r<=m.rect.x||m.rect.b<=m.rect.y)return 1;
 Screen *s=&screens[total];s->rect=m.rect;s->primary=m.flags&1;
 if(s->primary)primary=total;
 Device dev={0};dev.cb=sizeof dev;
 s->choice.uid[0]=0;
 if(EnumDisplayDevicesW(m.name,0,&dev,1))wsprintfW(s->choice.uid,L"%s",dev.uid);
 wsprintfW(s->choice.name,L"%s",m.name);
 int no=0;
 for(int i=0;i<31&&m.name[i];i++)if(m.name[i]>=48&&m.name[i]<=57)no=no*10+m.name[i]-48;
 wsprintfW(s->label,L"显示器 %d  ·  %d × %d%s",no?no:total+1,m.rect.r-m.rect.x,m.rect.b-m.rect.y,s->primary?L"  ·  主屏":L"");
 return ++total<16;
}
static int selected(Choice *p){
 if(!p->name[0])return -1;
 for(int i=0;i<total;i++){
 Choice *q=&screens[i].choice;
 if(p->uid[0]&&q->uid[0]?!lstrcmpiW(p->uid,q->uid):!lstrcmpiW(p->name,q->name))return i;}
 return -2;
}
static void updateScreenLabel(){
 int i=selected(&pending);
 if(screenButton)SetWindowTextW(screenButton,i==-2?L"指定屏幕已断开 · 暂用主屏  ▾":i==-1?L"跟随系统主屏  ▾":screens[i].label);
}
static void listScreens(){
 total=primary=0;EnumDisplayMonitors(0,0,collect,0);
 if(!total){screens[0].rect=(Rect){0,0,GetSystemMetrics(0),GetSystemMetrics(1)};scan=1;}
 else scan=0;
 updateScreenLabel();
}
static Rect targetRect(){
 if(scan)listScreens();
 int i=selected(&preferred);return screens[i<0?primary:i].rect;
}
static int storeChoice(Choice *p){
 if(RegSetKeyValueW(HK,PREF,L"screen",3,p,sizeof *p)){
 MessageBoxW(form,L"未能保存显示器选择。",CAP,48);return 0;}
 preferred=*p;return 1;
}
static void screenItems(I menu,Choice *choice){
 listScreens();
 int sel=selected(choice);
 AppendMenuW(menu,sel==-1?8:0,100,L"跟随系统主屏");
 for(int i=0;i<total;i++)AppendMenuW(menu,i==sel?8:0,101+i,screens[i].label);
 if(total<2)AppendMenuW(menu,3,0,L"多屏请使用 Win + P → 扩展");
}
static void chooseScreen(int id){
 if(id==100){pending.name[0]=pending.uid[0]=0;}
 else if(id>100&&id<=100+total)pending=screens[id-101].choice;
 updateScreenLabel();
}
