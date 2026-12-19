import subprocess as sp,struct as st,pathlib as pl
def run(s): sp.check_call(s.split())
def names(s): return sp.check_output(s.split()).decode().splitlines()
run('gcc -std=gnu11 -Os -ffreestanding -fno-asynchronous-unwind-tables -fshort-wchar -fpie -mabi=ms -mno-red-zone -maccumulate-outgoing-args -fno-stack-protector -c day.c')
dlls={'kernel32':'CreateMutexW VirtualAlloc VirtualFree GetTickCount64 lstrcmpiW ExitProcess FileTimeToSystemTime GetLastError GetModuleFileNameW GetModuleHandleW GetSystemTimeAsFileTime SystemTimeToFileTime SystemTimeToTzSpecificLocalTime TzSpecificLocalTimeToSystemTime'.split(),'gdi32':'BitBlt SaveDC IntersectClipRect RestoreDC StretchDIBits CreateCompatibleBitmap CreateCompatibleDC CreateFontW CreateSolidBrush DeleteDC DeleteObject GetDeviceCaps SelectObject SetBkMode SetTextColor SetViewportOrgEx'.split(),'advapi32':[],'shell32':[],'user32':[]}
for l in names('nm -u day.o'):
 n=l.split()[-1]
 if not any(n in a for a in dlls.values()):dlls['advapi32' if n.startswith('Reg') and not n.startswith('Register') else 'shell32' if n.startswith('Shell') else 'user32'].append(n)
with open('imp.s','w') as out:
 def p(s):print(s,file=out)
 p('.data\n.balign 8\nimports:')
 for d in dlls:p(f'.long oft{d},0,0,name{d},iat{d}')
 p('.zero 20\n.balign 8\nrelocs: .long 4096,12,0\n.balign 8\niat:')
 for d,ns in dlls.items():
  p(f'iat{d}:')
  for n in ns:p(f'slot{n}: .quad hint{n}')
  p('.quad 0')
 p('iatend:')
 for d,ns in dlls.items():
  p(f'.balign 8\noft{d}:')
  for n in ns:p(f'.quad hint{n}')
  p(f'.quad 0\nname{d}: .asciz "{d}.dll"')
  for n in ns:p(f'.balign 2\nhint{n}: .short 0\n.asciz "{n}"\n.text\n.global {n}\n{n}: jmp *slot{n}(%rip)\n.data')
pl.Path('link.ld').write_text('SECTIONS { . = 4096; .text : { *(.text*) *(.rodata*) } . = ALIGN(4096); .data : { *(.data*) *(.bss*) BYTE(0) } . = ALIGN(4096); finish = .; /DISCARD/ : { *(.comment*) *(.note*) } }')
run('as imp.s -o imp.o')
run('ld -T link.ld imp.o day.o -o linked')
sym={l.split()[2]:int(l.split()[0],16) for l in names('nm linked') if len(l.split())==3}
for name in ['text','data']: run(f'objcopy -O binary -j .{name} linked {name}.bin')
def align(b):return b+b'\0'*(-len(b)%512)
t=align(pl.Path('text.bin').read_bytes());d=align(pl.Path('data.bin').read_bytes())
base=sym['imports'];assert base%4096==0
pack=lambda fmt,*args:st.pack('<'+fmt,*args)
rv=sym['finish']
xml=pl.Path('manifest.xml').read_bytes()
rs=b''.join(pack('IIHHHHII',0,0,0,0,0,1,k,v) for k,v in [(24,0x80000018),(1,0x80000030),(0,72)])+pack('4I',rv+88,len(xml),65001,0)+xml
res=align(rs)
h=b'MZ' +bytes(58)+pack('I',64)+b'PE\0\0'+pack('HHIIIHH',0x8664,3,0,0,0,240,0x22)
h+=pack('HBBIIIIIQII6H4IHH4QII',523,14,0,len(t),len(d)+len(res),0,sym['start'],4096,0x140000000,4096,512,6,0,1,0,6,0,0,rv+4096,512,0,2,0x8160,1048576,4096,1048576,4096,0,16)
for i in range(16):h+=pack('II',*{1:(base,120),2:(rv,len(rs)),5:(sym['relocs'],12),12:(sym['iat'],sym['iatend']-sym['iat'])}.get(i,(0,0)))
for n,b,v,offset,flags in [(b'.text',t,4096,512,0x60000020),(b'.data',d,base,512+len(t),0xc0000040),(b".rsrc",res,rv,512+len(t)+len(d),0x40000040)]:h+=pack('8s6I2HI',n,len(b),v,len(b),offset,0,0,0,0,flags)
assert len(h)<=512
pl.Path('Daylight.exe').write_bytes(align(h)+t+d+res)
