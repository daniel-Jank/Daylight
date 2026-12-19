from fontTools.ttLib import TTFont
from fontTools.pens.basePen import BasePen
from fontTools.misc.bezierTools import splitQuadraticAtT
edges=[]; offsets=[0]
def add(p,q,r):
 if p[1]==r[1]:return
 if p[1]>r[1]:p,r=r,p
 edges.append(tuple(round(v*4) for point in [p,q,r] for v in point))
class Digit(BasePen):
 def _moveTo(self,p):self.start=p
 def _lineTo(self,r):
  p=self._getCurrentPoint()
  add(p,tuple((a+b)*.5 for a,b in zip(p,r)),r)
 def _qCurveToOne(self,q,r):
  p=self._getCurrentPoint()
  if (p[1]-q[1])*(r[1]-q[1])>0:
   for a in splitQuadraticAtT(p,q,r,(p[1]-q[1])/(p[1]+r[1]-2*q[1])):add(*a)
  else:add(p,q,r)
 def _closePath(self):self._lineTo(self.start)
for i,style in enumerate('Light Regular Semibold Bold ExtraBold'.split()):
 f=TTFont('/usr/share/fonts/truetype/open-sans/OpenSans-'+style+'.ttf')
 g=f.getGlyphSet()
 for n in range(11):
  pen=Digit(g)
  if n==1:
   thick=[98,162,235,305,387][i];x=620-thick/2;y=x+thick
   bar=round(thick*.81);a=[142,130,113,96,82][i]
   points=[(a,0),(a,bar),(x,bar),(x,1462-thick*1.04),(a+35,1240-thick*1.04),(a+35,1234),(x,1462),(y,1462),(y,bar),(1170-a,bar),(1170-a,0)]
   pen.moveTo(points[0])
   for p in points[1:]:pen.lineTo(p)
   pen.closePath()
  elif n==10:
   radius=[56,65,78,91,104][i]
   for cy in [490,940]:
    for k in range(8):
     import math
     def point(j,scale=1):
      t=j*math.pi/4
      return (585+radius*scale*math.cos(t),cy+radius*scale*math.sin(t))
     add(point(k),point(k+.5,1/math.cos(math.pi/8)),point(k+1))
  else:g[f.getBestCmap()[48+n]].draw(pen)
  offsets.append(len(edges))
with open('digits.h','w') as h:
 print('// Modified Open Sans numeric outlines. See NOTICE.txt.\nstatic const unsigned short indexOf[]={'+','.join(map(str,offsets))+'};\nstatic const short curves[][6]={',file=h)
 for e in edges:print('{'+','.join(map(str,e))+'},',file=h)
 print('};',file=h)
print(len(edges))
