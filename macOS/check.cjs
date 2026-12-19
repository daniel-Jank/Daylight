const vm=require('vm'),fs=require('fs'),assert=require('assert')
let ctx={ObjC:{import(){},unwrap:s=>s,registerSubclass(){}},$:(x)=>({writeToFileAtomicallyEncodingError(){return true}})}
Object.assign(ctx.$,{NSHomeDirectory(){return '/test'},NSFileManager:{defaultManager:{fileExistsAtPath(){return false}}},NSApplication:{},NSBundle:{mainBundle:{bundlePath:'Daylight.app'}}})
vm.runInNewContext(fs.readFileSync('Daylight.js','utf8'),ctx)
const realTick=ctx.tick;Object.assign(ctx,{display:{indexOfSelectedItem:1},keys:['','external'],effect:{selectedSegment:1},ui:{makeFirstResponder(){},orderOut(){}},mode:{selectedSegment:1},title:{stringValue:'test'},seg:{selectedSegment:4},auto:{state:0},span:[1,0,0,1].map(n=>({stringValue:''+n})),warning:{},initial:[0,0,0,0],c:{end:5,mode:1},d:{b:24,f:8},now:()=>100,tick(){}})
ctx.save();assert.equal(ctx.c.end,86501);assert.equal(ctx.c.w,4);assert.equal(ctx.c.screen,"external");assert.equal(ctx.c.effect,1)
ctx.d={...ctx.c};ctx.initial=[1,0,0,1];ctx.now=()=>110;ctx.d.b=0;ctx.save();assert.equal(ctx.c.end,86501)
ctx.d={...ctx.c};ctx.mode.selectedSegment=0;ctx.date={dateValue:{timeIntervalSince1970:220}};ctx.save();assert.equal(ctx.c.end,220)
ctx.d={...ctx.c};ctx.date.dateValue.timeIntervalSince1970=100;ctx.save();assert.equal(ctx.c.end,220);assert(ctx.warning.stringValue)
console.log('Mac logic simulation passed')
assert.equal(ctx.shapes.length,55)
for(let g of ctx.shapes)assert(g.length>0)
let primary={uid:'inner',id:1,screen:{frame:{origin:{x:0,y:0},size:{width:1440,height:900}}}},external={uid:'external',id:2,screen:{frame:{origin:{x:-1920,y:0},size:{width:1920,height:1080}}}}
let screens=[primary,external],layout=[],changes=[],draws=[],positions=[]
Object.assign(ctx,{ui:null,scan:()=>screens,menuForScreens(){},color:()=>({colorWithAlphaComponent(){}}),foot:{},wall:{setFrameDisplay(r){layout.push(r.origin.x)}},motion:{},frame:()=>0,safeRow(v,s,t,w,h){draws.push(s)},animate(h){changes.push(h)},c:{end:86501,screen:'external',b:24,f:8,effect:0},now:()=>100})
ctx.$.NSFont={systemFontOfSize:()=>1}
realTick();assert.deepEqual(draws,['1','00:00:01']);screens=[primary];realTick();screens=[primary,external];realTick()
assert.deepEqual(layout,[-1920,0,-1920]);assert.deepEqual(changes,[1080,900,1080])
ctx.now=()=>86502;realTick();assert.equal(draws.at(-1),'00:00:00')
const a=ctx.dimensions("12:26:04",true,1920,1080),b=ctx.dimensions("09:41:11",true,1920,1080)
assert.equal(a.width,b.width)
assert(ctx.dimensions('9999',false,900,1600).width<=900)
console.log('Screen selection, reconnection, display geometry, rollover and all 55 glyphs passed')
let painted=0,coords=0
function point(x,y){assert(Number.isFinite(x)&&Number.isFinite(y));coords++;return {x,y}}
function path(){return {moveToPoint(){},lineToPoint(){},curveToPointControlPoint1ControlPoint2(){},appendBezierPathWithOvalInRect(){}}}
const fakeColor={blendedColorWithFractionOfColor(){return fakeColor},colorWithAlphaComponent(){return fakeColor}}
Object.assign(ctx.$,{NSMakePoint:point,NSMakeSize:point,NSBezierPath:{get bezierPath(){return path()}},NSGraphicsContext:{currentContext:{}},NSImage:{alloc:{initWithSize(){return {}}}},NSColor:{blackColor:fakeColor,whiteColor:fakeColor},NSShadow:{alloc:{init:{}}},NSGradient:{alloc:{initWithStartingColorEndingColor(){return {drawInBezierPathAngle(){painted++}}}}}})
ctx.color=()=>fakeColor
for(let mode of [0,1,2]){
 ctx.c.effect=mode;ctx.cache={}
 for(let w=0;w<5;w++){ctx.c.w=w;for(let ch of '0123456789:'){
  const glyph=ctx.glyph(ch,390);assert(glyph.w>0&&glyph.h>0)
 }}
}
assert.equal(painted,110);assert(coords>1000)
console.log('Mac vector drawing mock passed for all 165 style and glyph combinations')
