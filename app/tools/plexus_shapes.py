# Reads the filled step paths of the LFO chart pages into 100 shapes of 16 steps: kind, height at left, height at right.
import re, sys
d = sys.argv[1]
names = (['Sine','Sin1','Sin2','Sin3','Sin4','Tria','Tri1','Tri2','Tri3','Tri4','Squa','Step','Stp1','saW']
  + ['saW%d'%i for i in range(1,7)] + ['Saw'] + ['Saw%d'%i for i in range(1,10)] + ['Xaw'] + ['Xaw%d'%i for i in range(1,10)]
  + ['-Sin'] + ['-Sn%d'%i for i in range(1,10)] + ['-saW'] + ['-sW%d'%i for i in range(1,10)] + ['-Saw'] + ['-Sw%d'%i for i in range(1,10)]
  + ['-Xaw'] + ['-Xw%d'%i for i in range(1,10)] + ['-XS'] + ['-XS%d'%i for i in range(1,10)] + ['Xtra'] + ['Xtr%d'%i for i in range(1,10)])

shapes=[]
X0={9:123.64,10:123.8,11:126.8,12:123.8}
for p in (9,10,11,12):
    s=open('%s/lfo%d.svg'%(d,p)).read().split('</defs>')[-1]
    W=14.906
    rows=[[None]*16 for _ in range(25)]; digit={}
    base={}
    items=[]
    for m in re.finditer(r'<path fill-rule="nonzero" fill="rgb\(([^)]*)\)"[^>]* d="([^"]*)"',s):
        col=m.group(1); path=m.group(2)
        pts=[tuple(map(float,q)) for q in re.findall(r'(-?[\d.]+) (-?[\d.]+)',path)]
        x0=min(a for a,b in pts);x1=max(a for a,b in pts);y1=max(b for a,b in pts);y0=min(b for a,b in pts)
        st=int((((x0+x1)/2)-X0[p])/W)
        if col.startswith('13.4'):
            last=path[path.rindex('M ',0,path.rindex('Z')):path.rindex('Z')+1]
            lp=[tuple(map(float,q)) for q in re.findall(r'(-?[\d.]+) (-?[\d.]+)',last)]
            if max(a for a,b in lp)-min(a for a,b in lp)<10: continue   # (the eye of a 4)
            row=int(round((max(b for a,b in lp)-52.0)/20.83)); st=int(((min(a for a,b in lp)+max(a for a,b in lp))/2-X0[p])/W)
            # which numeral: a 2 begins with its foot, a 3 with a curve, a 4 (its eye apart) with its stem's short step
            digit[(row,st)]=3 if re.match(r'M \S+ \S+ C',path) else 2 if abs(pts[0][0]-pts[1][0])>2 else 4
            path=last; pts=lp; x0=min(a for a,b in pts);x1=max(a for a,b in pts);y1=max(b for a,b in pts);y0=min(b for a,b in pts)
        items.append((col,path,x0,x1,y0,y1,st))
    for col,path,x0,x1,y0,y1,st in items:
        row=int(round((y1-52.0)/20.83)); by=y1
        assert 0<=row<25 and 0<=st<16,(p,row,st,y1)
        # the top contour: walk the path's commands
        toks=re.findall(r'[MLCZ]|-?[\d.]+',path); i=0; cur=None; segs=[]
        while i<len(toks):
            c=toks[i]; i+=1
            if c=='Z': break
            n={'M':1,'L':1,'C':3}[c]
            q=[(float(toks[i+2*k]),float(toks[i+2*k+1])) for k in range(n)]; i+=2*n
            if c!='M': segs.append((c,[cur]+q))
            cur=q[-1]
            if c=='M': first=cur
        segs.append(('L',[cur,first]))
        # top: the segment spanning the whole width that is not the base line
        best=None
        for c,q in segs:
            if abs(abs(q[0][0]-q[-1][0])-(x1-x0))<0.6 and (x1-x0)>13:
                if c=='L' and abs(q[0][1]-by)<0.2 and abs(q[-1][1]-by)<0.2: continue
                if best is None or q[0][1]+q[-1][1]<best[1][0][1]+best[1][-1][1]: best=(c,q)
        assert best,(p,row,st,path)
        c,q=best
        if q[0][0]>q[-1][0]: q=q[::-1]
        h=lambda y:(by-y)/14.906
        v0,v1=h(q[0][1]),h(q[-1][1])
        curve=0
        if c=='C':
            a=abs(q[1][1]-q[0][1])<0.4; b=abs(q[2][1]-q[3][1])<0.4
            curve=(1 if a else 0)+(2 if b else 0)
        a12,b12=round(v0*48),round(v1*48)
        assert abs(v0*48-a12)<0.45 and abs(v1*48-b12)<0.45,(p,row,st,v0,v1)
        assert rows[row][st] is None,(p,row,st)
        rows[row][st]=[a12,b12,curve,1]
    for (row,st),m in digit.items():
        print('mult',p,row,st,m,names[(p-9)*25+row],rows[row][st])
        rows[row][st][3]=m
    shapes+=rows
out=['// LFO shapes of PLEXUS: the hundred waves of the Loupe 1.1.5 chart, sixteen steps each (made by tools/plexus_shapes.py).','// A step: where it begins and ends (48ths of a step\'s length of delay), its curve (0 straight, 1 flat at its','// start, 2 flat at its end, 3 both), and how many times its height.']
for n,r in zip(names,shapes):
    out.append('{"%s", {{%s}}},'%(n.replace('Sine','Sine'),', '.join('{%d, %d, %d, %d}'%tuple(x if x else (0,0,0,1)) for x in r)))
open('plexus_lfo.inc','w').write('\n'.join(out)+'\n')
K={}
for n,r in zip(names,shapes):
    s=''
    for x in r:
        if not x: s+=' 0 ';continue
        k={(0,48):'/ ',(0,24):'/2',(0,16):'/3',(48,0):'\\ ',(24,0):'\\2',(16,0):'\\3',(48,48):'1 '}.get((x[0],x[1]),'%d>%d'%(x[0],x[1]))
        s+=(k+('~' if x[2] else '')+('x%d'%x[3] if x[3]>1 else '')).ljust(4)+' '
    print(n.ljust(5),s)
