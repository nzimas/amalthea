#!/usr/bin/env python3
"""KNOSSOS's recipes -> src/knossos_recipes.inc. Append only: sessions name a recipe by its place.
The first family is the twelve patch sheets of the instrument's manual, read off their drawings. VOLUME comes from
tools/knossos_volumes.txt (tools/knossos_level.cpp measures it)."""
import math, os
HERE = os.path.dirname(os.path.abspath(__file__))
V = ["vco","vcoeg","vcoseq","fm","mod","modeg","modseq","lv","lr","lm","ln","tone","fold","foldeg","foldseq","bias","cut","cuteg","cutseq","res","mode",
     "blend","umix","vol","spread","trig","eg1","eg2","tempo","c1","c2","r1","r2","order","sync","qtz","chain","l1","l2","w1","w2","off"]
INS = ["vco","sync","mod","blend","vcw","fold","vcwvca","vcf","cut","vcfvca","u1","u2","eg2","clk1","flip1","clk2","flip2","trig","reset"]
OUTS = ["vca","mvco","noise","mixer","eg1","eg2","umix","cv1","trig1","cv2","trig2","clock"]
STEPS = ["1","1/2","1/4d","1/4","1/8d","1/4t","1/8","1/16d","1/8t","1/16","1/16t","1/32"]
ORDER = {"par":0, "wf":1, "fw":2}   # parallel, VCW into VCF, VCF into VCW
BASE = dict(vco=.5,vcoeg=.5,vcoseq=1,fm=0,mod=.62,modeg=.5,modseq=1,lv=.5,lr=0,lm=0,ln=0,tone=.5,fold=0,foldeg=.5,foldseq=0,bias=.5,cut=1,cuteg=.5,cutseq=0,res=0,mode=0,
            blend=0,umix=0,vol=.6,spread=0,trig=.5,eg1=.3,eg2=.5,tempo="1/16",c1=0,c2=0,r1=.35,r2=.35,order="par",sync=1,qtz=0,chain=0,l1=8,l2=8,w1=0,w2=0,off=0)
def N(midi): return min(1, max(0, (midi - 11.6237) / 97.608))          # the VCO's knob for a note
def H(hz):                                                             # the MOD VCO's for a frequency
    o = max(0, math.log2(hz / .75)); return max(0, min(1, (-5.76 + math.sqrt(5.76**2 + 4*4.94*o)) / (2*4.94)))
def M(midi): return H(440 * 2 ** ((midi - 69) / 12))
def C(hz): return math.log2(hz / 20) / 9.97                            # CUTOFF's
def D(s):                                                              # a DECAY's for the seconds it takes to 1%
    at, t = [0,.2,.5,.8,1], [.0025,.048,.105,1.8,2.4]; s /= 4.6
    if s <= t[0]: return 0
    for k in range(4):
        if s <= t[k+1]: return at[k] + (at[k+1]-at[k]) * math.log(s/t[k]) / math.log(t[k+1]/t[k])
    return 1
R = []; FAM = []
def family(name): FAM.append(name)
def r(name, b1, b2, cables="", _={}, **k):
    k = {**_, **k}
    for x in k: assert x in BASE, x
    v = dict(BASE); v.update(k)
    v["tempo"] = (STEPS.index(v["tempo"]) + .5) / 12 if isinstance(v["tempo"], str) else v["tempo"]
    v["order"] = ORDER[v["order"]]; v["l1"] -= 1; v["l2"] -= 1
    cab = [-1] * len(INS)
    for c in cables.split():
        o, i = c.split(">"); cab[INS.index(i)] = OUTS.index(o)
    bits = [sum(1 << j for j, ch in enumerate(b) if ch == "x") for b in (b1, b2)]
    R.append((len(FAM) - 1, name, [float(v[x]) for x in V], cab, bits))

# ---- the manual's sheets
family("PATCH SHEETS")
r("SIMPLE START","..xxx.x.",".xxx..x.",fold=.2,foldseq=1,bias=.02,blend=.5,eg1=.3,eg2=.3,lv=.97,r1=.8,r2=0,tempo="1/16",cut=.97)
r("LOST WAY","x.xxx.xx","......x.","trig1>flip2",vco=.52,mod=.24,modseq=0,lv=.8,ln=.3,tone=.22,lm=.3,fold=.12,foldeg=.42,bias=.72,order="wf",blend=.95,cut=.4,cutseq=1,res=.78,mode=.95,c1=.3,c2=.3,r1=.62,r2=.68,trig=.66,eg1=.38,eg2=.5)
r("DRY BRUSHES",".x.xx.xx",".x...x.x","eg1>blend mvco>vcw",mod=.64,vcoeg=.45,modeg=.44,modseq=.5,lv=.97,ln=.8,tone=.93,lm=.97,fold=.43,foldeg=.4,blend=.5,cut=.03,cuteg=.93,cutseq=.62,res=.1,c1=.95,c2=.95,r1=.4,r2=.8,trig=.4,eg1=.35,eg2=.22,tempo="1/16")
r("CELESTIAL","x..x....","..x..x..","eg2>blend mvco>u1 umix>vcwvca eg1>flip1",vco=.6,mod=.5,modseq=.42,lv=.9,lr=.65,lm=.57,fold=.5,foldeg=.65,foldseq=.65,bias=.2,order="wf",blend=.14,cut=.2,cuteg=.93,cutseq=.95,res=.6,mode=.5,c1=.97,c2=.97,r1=.95,r2=.5,trig=.8,eg1=.35,eg2=.65,tempo="1/8",umix=.5)
r("SPIRAL","x.xx.x..",".xx.x...","eg1>vco mvco>blend mixer>vcw",vco=.6,vcoeg=.5,vcoseq=.3,fm=.5,mod=.7,modeg=.85,modseq=.05,lv=.9,lm=.95,fold=.38,foldeg=.65,foldseq=.3,bias=.23,order="wf",blend=.5,cut=.27,cuteg=.93,cutseq=.95,res=.9,mode=.5,c1=.9,c2=.5,r1=.9,r2=.5,trig=.6,eg1=.65,eg2=.9,tempo="1/2")
r("MAGENTA","xx.x....","x..xx...","mixer>u1 mvco>u2 umix>vcw trig2>flip1",mod=.1,modeg=.6,modseq=.8,lv=.95,lm=.95,fold=.38,foldseq=.35,bias=.02,order="fw",blend=.5,cut=.1,cuteg=.65,res=.38,mode=.6,c1=.5,c2=.65,r1=.35,umix=.5,r2=.02,eg1=.65,eg2=.65)
r("FRONTIERS",".xx..x.x","x....x..","mixer>vcw mvco>fold trig2>flip1",vco=.63,vcoseq=1,fm=.05,mod=.12,modseq=.3,lv=.95,lm=.95,tone=.95,fold=.27,foldeg=.2,foldseq=.3,bias=.62,order="wf",blend=.5,cut=.12,cuteg=.93,cutseq=.65,res=.05,mode=.38,c1=.35,c2=.95,r1=.85,r2=.8,trig=.55,eg1=.35,eg2=.35)
r("SYNDRUMS","xx.x....",".xx..x.x","mvco>vcw clock>fold",vcoeg=.65,vcoseq=.08,mod=.66,modeg=.65,modseq=.05,lv=.95,lm=.95,tone=.95,fold=.12,foldeg=.65,bias=.02,order="fw",blend=.6,cut=.12,cuteg=.8,cutseq=.95,res=.92,mode=.38,c1=.35,c2=.95,r1=.06,r2=.35,trig=.6,eg1=.35,eg2=.35)
r("MECHANICAL BIRDS","x..x..x.","..x.x...","mvco>clk1 umix>vco mixer>vcwvca",vco=.76,vcoeg=.38,vcoseq=.2,mod=.5,modeg=.62,modseq=1,lv=.5,lr=.2,fold=.6,foldeg=.23,order="wf",blend=.95,cut=.8,cuteg=.38,cutseq=.2,res=.6,mode=.95,umix=.3,c1=.95,c2=.95,r1=.5,r2=.5,trig=.5,eg1=.25,eg2=.5,tempo="1/8")
r("KICKS FOLLOW","x..xx.x.","x...","mvco>vcf eg1>vcfvca trig1>eg2",vco=.6,vcoeg=.5,mod=M(31),modeg=.62,lv=.5,lr=.3,fold=.6,foldeg=.6,bias=.6,blend=.55,cut=.24,cuteg=.62,res=.2,trig=1,eg1=.3,eg2=.25,c1=.9,r1=.5,r2=.12,l2=4,tempo="1/8",umix=.95)
r("TWINKLE","x.x.x.x.","x..x.x..","mvco>vcf eg1>vcwvca eg2>cut trig2>eg2 trig1>clk2",vco=N(60),mod=M(72),lv=.5,fold=.12,blend=.5,cut=.36,cuteg=.57,cutseq=.9,res=.25,mode=.95,c2=.95,r1=.42,r2=.42,trig=0,eg1=.65,eg2=.65,l2=7,spread=.5)
r("OOZE","x..x.x..",".x..x..x","umix>vco noise>mod mvco>u1 cv2>blend trig1>flip2",mod=.2,modseq=.05,lv=.95,lm=.25,fold=.46,foldseq=.95,order="wf",blend=.7,cut=.12,cuteg=.63,cutseq=.95,res=.8,mode=.55,umix=.04,c1=.95,r1=.7,r2=.7,trig=.02,eg1=.35,eg2=.65,tempo="1/8",chain=1)

family("BELLS")   # ring, through-zero FM, little folding, long second envelope
B=dict(eg2=D(3),eg1=D(.6),tempo="1/8")
r("KNOWN BRONZE","x..x..x.","x....x..",_=B,vco=N(60),fm=.35,mod=M(79),lv=.45,lr=.25,r1=.45,r2=.2,l1=7,l2=8,blend=.1,spread=.3)
r("GLASS COLUMN","x.x..x..","...x...x",_=B,vco=N(72),fm=.2,mod=M(91),lv=.4,r1=.3,r2=.5,l1=7,l2=5,fold=.1,foldeg=.6)
r("SUNKEN BELL","x.......","....x...",_={**B,"eg2":1,"tempo":"1/4"},vco=N(43),fm=.5,mod=M(62),modseq=.1,lv=.5,lr=.4,r1=.25,blend=.6,cut=C(900),cuteg=.62,res=.3,l1=5,l2=7)
r("RAIN ON TIN","xx.x.xx.","x.x..x.x",_={**B,"eg2":D(.35),"tempo":"1/16"},vco=N(84),fm=.3,mod=M(87),lr=.5,lv=.2,r1=.4,r2=.5,c1=.2,l1=7,l2=6)
r("PROCESSION","x...x...","..x...x.",_={**B,"tempo":"1/4"},vco=N(55),mod=M(67),lr=.6,lv=.15,lm=.1,r1=.35,r2=.35,blend=.5,cut=C(2500),mode=.5,res=.5,spread=.6,l2=7)
r("MUSIC BOX","x.xx.xx.","x.......",_={**B,"eg2":D(1),"tempo":"1/8"},vco=N(79),lv=.5,fold=.08,foldeg=.56,r1=.42,r2=0,fm=.12,mod=M(98),modseq=0,trig=.35)
r("WRONG CATHEDRAL","x..x....","x.x.....",_={**B,"eg2":1,"tempo":"1/2"},vco=N(48),fm=.62,mod=M(54),lv=.55,lr=.3,r1=.3,r2=.5,order="wf",blend=.8,cut=C(1400),cuteg=.7,res=.4,l1=3,l2=4)
r("BEATEN PLATE","x.x.x...",".x...x..","cv2>fold",_=B,vco=N(62),fm=.45,mod=M(81),modseq=.4,lv=.5,foldeg=.7,fold=.15,bias=.6,r1=.4,r2=.6,c2=.3,l1=5)
r("TWO CLAPPERS","x..x..x.","x...x...","mvco>vcf trig2>eg2 eg1>vcwvca",eg1=D(2),eg2=D(3),trig=0,vco=N(60),mod=M(67),lv=.5,blend=.5,cut=C(3000),r1=.4,r2=.4,l1=7,l2=5,spread=.8,tempo="1/8")

family("KICKS")   # a pitch that falls
K=dict(vcoseq=.0,eg1=D(.12),eg2=D(.45),trig=0,tempo="1/16",r1=.2)
r("FOUNDATION","x...x...","..x...x.",_=K,vco=N(31),vcoeg=.72,lv=.65)
r("CLAY FLOOR","x..x..x.","....x...",_={**K,"trig":.25},vco=N(29),vcoeg=.68,lv=.9,ln=.12,tone=.1,blend=.6,cut=C(300),cuteg=.7,res=.2)
r("BROKEN STEP","x..x.x..","x.x...x.",_={**K,"trig":.35},vco=N(33),vcoeg=.7,lv=1,fold=.3,foldeg=.65,c1=.15,c2=.35,l1=7)
r("BULL","x...x..x","..x.....",_={**K,"eg2":D(.8),"trig":.2},vco=N(26),vcoeg=.66,lv=1,lm=.3,mod=M(38),modseq=0,modeg=.6,fold=.35,foldeg=.6,bias=.6)
r("KICK AND ITS ANSWER","x...x...","..x..x.x","mvco>vcf eg1>vcwvca trig2>eg2 cv2>cut",_={**K,"eg1":D(.35),"eg2":D(.15)},vco=N(30),vcoeg=.64,lv=.6,mod=M(60),blend=.45,cut=C(700),cuteg=.7,res=.7,mode=.6,r2=.5,l2=7,c2=.3,spread=.3)
r("HOLLOW DOOR","x.....x.","...x....",_={**K,"eg2":D(.3),"trig":.3},vco=N(38),vcoeg=.63,lv=.7,order="wf",fold=.45,foldeg=.35,blend=.9,cut=C(220),cuteg=.6,res=.75)
r("FOUR TO THE WALL","x...","x.x.x.x.",_={**K,"trig":.15},vco=N(32),vcoeg=.75,lv=.8,fold=.1,foldeg=.62,l1=4,ln=.1,tone=.9)
r("STAGGER","x.x..x.x","x..x..x.",_={**K,"trig":.4,"tempo":"1/16t"},vco=N(34),vcoeg=.69,lv=.85,fold=.2,foldeg=.6,c1=.4,l1=8,l2=7)

family("BONGOS")  # short, tuned, talking skins
G=dict(eg1=D(.08),eg2=D(.25),tempo="1/16")
r("ELECTRIC SKINS","x.xx.x.x",".x..x.x.",_=G,vco=N(53),vcoeg=.56,lv=.5,r1=.45,c1=.2,l1=7)
r("CAVE DANCE","x..x.xx.","..x.x..x",_=G,vco=N(45),vcoeg=.6,lv=.75,fold=.12,foldseq=.4,r1=.4,c1=.25,c2=.25,l2=6,blend=.3,cut=C(800),res=.5,cuteg=.6)
r("THUMB AND PALM","x.x.x.xx","x..x..x.","mvco>vcf eg1>vcwvca trig2>eg2",_={**G,"trig":0,"eg1":D(.2)},vco=N(57),vcoeg=.55,mod=M(50),modeg=.5,lv=.5,blend=.5,cut=C(900),res=.3,r1=.35,r2=.35,l1=7,l2=5,spread=.7)
r("TALKING POT","x...x.x.",".x.x...x",_={**G,"eg1":D(.3),"eg2":D(.35)},vco=N(48),vcoeg=.42,lv=.6,fold=.2,foldeg=.6,r1=.5,c1=.3,tempo="1/8t")
r("SEVEN OVER FIVE","x.x.xx.","x..x.",_=G,vco=N(60),vcoeg=.55,lv=.5,lr=.3,mod=M(64),r1=.4,r2=.5,l1=7,l2=5,spread=.2)
r("DRY GOURDS","xxx.xx.x","x.x.x.xx",_={**G,"eg2":D(.12),"tempo":"1/32"},vco=N(67),vcoeg=.6,lv=.4,ln=.15,tone=.7,r1=.5,c1=.3,c2=.3,l1=7,l2=6)
r("PROCESS OF FEET","x.x.x...","..x...x.",_=G,vco=N(41),vcoeg=.6,lv=.9,fold=.15,foldeg=.6,bias=.65,r1=.25,blend=.4,cut=C(500),cutseq=.5,res=.6,r2=.6,l1=5,l2=8)
r("WATER DRUM","x..x....","x.x..x..",_={**G,"eg1":D(.5),"eg2":D(.6)},vco=N(50),vcoeg=.4,lv=.5,blend=1,cut=C(350),cuteg=.68,res=.85,mode=.4,r1=.45,c1=.35,l2=6,tempo="1/8")

family("TWO VOICES")  # the duophonic patch: VCO through the folder, MOD VCO through the filter
T=dict(trig=0,blend=.5,lv=.5,spread=.8)
TC="mvco>vcf eg1>vcwvca trig2>eg2"
r("CONVERSATION","x.x..x.x",".x.x.x..",TC,_=T,vco=N(60),mod=M(60),eg1=D(.8),eg2=D(.8),fold=.15,cut=C(1800),r1=.4,r2=.4,l1=7,l2=6,c1=.1,c2=.1,tempo="1/8")
r("CANON","x..x.x..",".......",TC,_=T,vco=N(64),mod=M(52),eg1=D(1.2),eg2=D(1.2),fold=.1,cut=C(1400),r1=.4,r2=.4,chain=1,off=3,l1=8,l2=8,tempo="1/8")
r("STONE AND WATER","x...x...","x.xx.x.x",TC,_=T,vco=N(48),mod=M(72),eg1=D(1.5),eg2=D(.25),fold=.3,foldeg=.6,cut=C(3500),res=.4,mode=.4,r1=.2,r2=.5,c2=.25,l2=7)
r("LEFT WALL RIGHT WALL","x.x.x.x.",".x.x.x.x",TC,_=T,vco=N(57),mod=M(57),eg1=D(.2),eg2=D(.2),fold=.22,foldseq=.3,cut=C(1200),cutseq=.5,res=.5,r1=.4,r2=.4,c1=.2,c2=.2,l1=7,l2=5)
r("SLOW AND QUICK","x.......","xx.xx.x.",TC+" trig1>reset",_=T,vco=N(50),mod=M(74),eg1=1,eg2=D(.15),fold=.25,foldeg=.6,cut=C(2500),r1=.3,r2=.5,l2=7,c2=.2)
r("THREE AGAINST FOUR","x..x..x.","x...x...",TC,_=T,vco=N(55),mod=M(62),eg1=D(.6),eg2=D(1),fold=.18,bias=.6,cut=C(900),cuteg=.6,res=.3,r1=.35,r2=.3,l1=6,l2=8,tempo="1/8t")
r("UNISON SPLIT","x.xx.x..","x.xx.x..",TC,_=T,vco=N(48),mod=M(60),eg1=D(.5),eg2=D(.5),fold=.3,foldeg=.65,cut=C(700),cuteg=.65,res=.5,r1=.35,r2=.35,chain=1,off=0)
r("HIGH THREAD LOW THREAD","x..x..x.","x.......",TC+" trig1>clk2",_=T,vco=N(72),mod=M(36),eg1=D(.4),eg2=D(2),fold=.08,cut=C(500),cutseq=.2,r1=.4,r2=.3,l1=7,l2=3,tempo="1/16")

family("BASS")
A=dict(trig=.3,tempo="1/16",eg1=D(.25),eg2=D(.4))
r("UNDER THE PALACE","x..x..x.","..x...x.",_=A,vco=N(33),lv=.9,r1=.18,order="wf",fold=.3,foldeg=.6,blend=1,cut=C(250),cuteg=.68,res=.35)
r("RUBBER WALL","x.xx..x.","x...x...",_=A,vco=N(36),lv=.8,r1=.25,fold=.35,foldeg=.65,bias=.62,c1=.1,l1=7)
r("SQUARE STONE","x...x.x.",".x.....x",_=A,vco=N(31),lv=1,r1=.2,fold=.62,bias=.56,order="wf",blend=1,cut=C(400),cuteg=.62,res=.25)
r("WIDTH","x.x..x..","...x...x",_={**A,"eg2":D(.9)},vco=N(38),lv=.8,lm=.22,mod=H(.6),modseq=0,fold=.65,order="wf",blend=.9,cut=C(700),cuteg=.58,r1=.2,tempo="1/8")
r("DRAGGED CHAIN","x..xx.x.","x.x...x.",_=A,vco=N(34),lv=.7,fm=.3,mod=M(34),modseq=0,fold=.25,foldseq=.5,r1=.2,r2=.4,blend=.5,cut=C(300),cutseq=.5,res=.6,c2=.3)
r("SUB THREAD","x.......","x...x...",_={**A,"eg2":D(1.8),"tempo":"1/8"},vco=N(28),lv=.5,r1=.2,lm=.15,mod=M(40),modseq=0,l1=5,l2=7)
r("ACID LAMP","x.xxx.xx",".x..x...",_={**A,"trig":.35},vco=N(38),lv=1,r1=.35,c1=.08,fold=.5,order="wf",blend=1,cut=C(300),cuteg=.7,cutseq=.3,r2=.4,res=.93,l1=7)
r("HORN BEHIND STONE","x.....x.","..x.....",_={**A,"eg1":D(1),"eg2":D(1.2),"tempo":"1/8"},vco=N(36),lv=1,r1=.2,fold=.4,foldeg=.4,bias=.7,order="fw",cut=C(500),cuteg=.6,res=.4,blend=.1,l1=7)

family("METAL")
X=dict(tempo="1/16",eg1=D(.1),eg2=D(.2))
r("HATS","x.x.x.x.",".x..x.xx",_=X,vco=N(96),vcoseq=0,fm=.7,mod=M(84),modseq=.2,lv=.5,ln=.35,tone=.9,blend=1,cut=C(7000),mode=1,res=.3,r2=.5,trig=.4)
r("ANVIL","x...x...","..x..x..",_={**X,"eg2":D(.8)},vco=N(62),fm=.8,mod=M(80),lr=.5,lv=.4,fold=.4,foldeg=.65,r1=.3,r2=.4,l2=6)
r("SCRAPYARD","x.xx.x.x","x..x.xx.",_=X,vco=N(70),fm=.9,mod=M(73),vcoseq=.5,modseq=.5,lv=.6,lr=.5,fold=.35,foldseq=.5,bias=.7,r1=.6,r2=.6,c1=.4,c2=.4,l1=7,l2=5)
r("CHAIN LINKS","xx.xx.x.","x.x.x.xx",_={**X,"tempo":"1/32","eg2":D(.12)},vco=N(84),fm=.55,mod=M(89),lr=.6,lv=.2,r1=.5,r2=.5,c1=.3,blend=.5,cut=C(4000),mode=1,res=.6,spread=.4)
r("BENT GIRDER","x.......","...x....",_={**X,"eg1":1,"eg2":1,"tempo":"1/4"},vco=N(45),vcoeg=.47,fm=.6,mod=M(52),modeg=.55,lv=.6,lr=.4,fold=.3,foldeg=.7,bias=.4,r1=.3,l1=5,l2=7)
r("CRASH OF PLATES","x.....x.","....x...",_={**X,"eg2":D(2),"tempo":"1/8"},vco=N(77),vcoseq=.3,fm=1,mod=M(86),lv=.6,ln=.4,tone=.8,blend=.8,cut=C(5000),mode=.8,res=.2,r1=.5)
r("COWBELL MAZE","x.xx.x..","x..x..x.",_=X,vco=N(68),mod=M(75),modseq=0,lv=.7,lm=.7,lr=.5,vcoseq=0,blend=1,cut=C(1600),mode=1,res=.6,cutseq=.3,r2=.5,l1=7)
r("STRUCK PIPE","x..x..x.",".x...x..",_={**X,"eg2":D(.6)},vco=N(58),fm=.4,mod=M(77),modseq=.1,fold=.5,foldeg=.35,bias=.55,lv=.5,r1=.35,c1=.2)
r("GEAR TEETH","xxxxxxxx","x..x..x.",_={**X,"eg2":D(.08)},vco=N(65),vcoseq=.2,fm=.6,mod=M(66),modseq=.6,lr=.5,lv=.4,r1=.6,r2=.6,c1=.5,c2=.5,l1=5,l2=7,trig=.45)

family("BIRDS")   # the MOD VCO clocks, the envelopes whistle
Y=dict(tempo="1/8",eg1=D(.12),eg2=D(.3),lv=.45)
r("AVIARY","x..x.x..","..x..x.x","mvco>clk1",_=Y,vco=N(88),vcoeg=.42,vcoseq=.4,mod=H(9),modseq=.4,c1=.8,c2=.8,r1=.5,r2=.5)
r("ONE BIRD, SHORT SONG","x.xx....","x...",_=Y,vco=N(91),vcoeg=.58,fm=.1,mod=H(18),modseq=.1,r1=.35,l1=7,l2=4)
r("NIGHT INSECTS","xxxxx...","x.x.x...","mvco>clk1",_={**Y,"eg2":D(.06)},vco=N(98),vcoseq=.1,mod=H(22),modseq=.3,r1=.3,r2=.5,c1=.4,c2=.6,spread=.2,trig=.2)
r("FLOCK TURNING","x.x.x.x.","x..x....","umix>vco",_=Y,vco=N(80),vcoseq=.3,mod=H(14),modeg=.62,modseq=.4,umix=.2,r1=.5,r2=.5,c1=.6,c2=.4,blend=.6,cut=C(3000),mode=1,res=.5)
r("CUCKOO MACHINE","x..x....","....x..x",_={**Y,"eg2":D(.5)},vco=N(76),vcoeg=.48,r1=.3,c1=.1,l1=6,l2=7,fold=.08)
r("WIRE SPARROWS","xx.x.x.x","x.xx..x.","eg1>flip2",_=Y,vco=N(93),vcoeg=.35,vcoseq=.35,fm=.4,mod=M(70),modseq=.5,r1=.6,r2=.6,c1=.5,l1=7,l2=5,tempo="1/16")
r("OWL IN THE HALL","x.......","...x....",_={**Y,"eg1":D(1),"eg2":D(1.5),"tempo":"1/4"},vco=N(64),vcoeg=.53,fm=.06,mod=H(5.5),modseq=0,ln=.12,tone=.4,r1=.2,l1=5,l2=7)

family("DRONES")  # the VCAs held open by the MOD VCO or a sequencer
O=dict(tempo="1/2",eg1=1,eg2=1,r1=.25,r2=.3)
r("LONG CORRIDOR","x...x...","..x...x.","umix>vcwvca umix>vcfvca mvco>u1 eg2>u2",_=O,umix=.5,vco=N(43),mod=H(.12),modseq=0,lv=.7,fold=.35,foldseq=.3,blend=.4,cut=C(700),cutseq=.3,res=.5,spread=.6)
r("FOLDING TIDE","x..x....","x.....x.","mvco>fold umix>vcwvca umix>vcfvca mvco>u1 eg2>u2",_=O,umix=.35,vco=N(40),mod=H(.2),modseq=0,lv=.8,fold=.45,foldeg=.75,order="wf",blend=.6,cut=C(900),res=.3,spread=.4)
r("THE TURNING","x.......",".x...x..","mvco>blend umix>vcwvca umix>vcfvca eg1>u1 eg2>u2",_=O,umix=.8,vco=N(48),mod=H(.3),modseq=.1,lv=.7,fold=.5,bias=.6,blend=.5,cut=C(600),res=.6,mode=.4,spread=1,c1=.2)
r("BREATH OF THE BULL","x...x...","x.......",_=O,vco=N(31),fm=.25,mod=H(27),modseq=0,lv=.8,ln=.25,tone=.15,fold=.4,foldeg=.6,blend=.55,cut=C(350),cuteg=.65,res=.4,spread=.3,l1=5,l2=3)
r("STACKED FIFTHS","x.x.x.x.","x..x..x.",_={**O,"tempo":"1/4"},vco=N(48),mod=M(55),lv=.35,lm=.35,fold=.15,blend=.5,cut=C(1100),res=.2,r1=.25,r2=.25,spread=.5,l2=7)
r("SINGING STONE","x.......","....x...","cv1>cut",_=O,vco=N(52),lv=.8,lm=.5,mod=H(.4),modseq=0,fold=.55,order="wf",blend=1,cut=C(900),cuteg=.75,res=.97,mode=.6,r1=.4,l1=5)
r("SLOW BEATING","x...x...","x...x...",_=O,vco=N(45),mod=M(45)+.0005,modseq=.98,vcoseq=1,lv=.4,lm=.4,fold=.25,foldeg=.6,blend=.35,cut=C(800),r1=.15,r2=.1,spread=.4)
r("FAR FURNACE","x.......","..x.....","noise>cut",_=O,vco=N(33),lv=.9,ln=.6,tone=.1,fold=.5,bias=.65,blend=.7,cut=C(300),cuteg=.6,res=.6,spread=.5,l2=7)

family("BRUSHES") # noise, shaped
S=dict(tempo="1/16",vcoseq=0,eg1=D(.1),eg2=D(.18))
r("BROOM","x.x.x.x.",".x.x.xx.",_=S,lv=0,ln=.5,tone=.75,blend=1,cut=C(3000),cuteg=.6,cutseq=.4,r2=.5,res=.4,mode=.8)
r("SNARE IN THE WELL","....x...","..x..x.x",_={**S,"eg2":D(.35),"trig":.25},vco=N(55),vcoeg=.58,lv=.5,ln=.45,tone=.65,blend=.5,cut=C(2500),cuteg=.6,res=.3)
r("SAND CLOCK","xxxxxxxx","x..x..x.",_={**S,"eg2":D(.05)},lv=0,ln=.5,tone=1,blend=1,cut=C(6000),mode=1,res=.4,cutseq=.6,r2=.6,c2=.5,trig=.6)
r("WIND IN THE SHAFT","x...x...","..x....x",_={**S,"eg1":1,"eg2":1,"tempo":"1/2"},lv=.0,ln=.6,tone=.4,blend=1,cut=C(600),cutseq=1,r2=.35,cuteg=.6,res=.92,mode=.8,c2=.4)
r("TUNED DUST","x.xx.xx.","x.x..x.x",_=S,lv=0,ln=.6,tone=.6,blend=1,cut=C(900),cutseq=1,r2=.45,res=1,mode=.9,c2=.15,l1=7,l2=7,trig=.6)
r("GRIT FOLDED","x..xx.x.","x.x...x.",_=S,lv=.2,ln=.6,tone=.3,fold=.4,foldeg=.65,blend=.2,cut=C(800),r1=.4,c1=.3)
r("BRUSHED SWING","x.xx.x","x..x..","noise>vcw",tempo="1/8t",eg1=D(.1),eg2=D(.18),vco=N(62),vcoseq=1,r1=.3,lv=.5,fold=.2,blend=.5,cut=C(1500),cuteg=.6,res=.3,l1=6,l2=6)
r("STATIC PRAYER","x.x.x...","x....x..","noise>fold",tempo="1/8",eg1=D(.4),eg2=D(1),vco=N(57),lv=.5,fold=.3,foldeg=.62,r1=.35,blend=.2,cut=C(1200),l1=5,l2=7,c1=.15)

family("GLITCH")  # CORRUPT wide open, sequencers flipping each other
Q=dict(tempo="1/32",eg1=D(.06),eg2=D(.12),c1=.8,c2=.8,r1=.6,r2=.6)
r("BROKEN THREAD","x.x.x.x.","x..x..x.","trig1>flip2 trig2>flip1",_=Q,vco=N(60),vcoeg=.65,lv=.6,fold=.3,foldseq=.6,blend=.3,cut=C(1500),cutseq=.7,res=.6,l1=7,l2=5)
r("AUTOMATON ARGUES","xx.x..x.",".x.xx..x","mvco>clk2 trig2>trig",_=Q,vco=N(48),vcoeg=.7,mod=H(11),modeg=.6,modseq=.3,lv=.8,fm=.2,fold=.35,foldeg=.65,trig=.4)
r("BUFFER UNDER RUN","xxxx....","x.x.....","noise>reset",_={**Q,"c1":.2,"c2":.2},vco=N(64),vcoseq=1,lv=.5,lr=.5,mod=M(57),fold=.2,foldeg=.6,l1=7)
r("RATCHET WHEEL","x.x.x.xx","x....x..","mvco>clk1",_={**Q,"tempo":"1/8"},vco=N(50),vcoeg=.62,mod=H(8),modseq=.6,lv=.7,fold=.25,foldeg=.62,trig=.2,l2=7)
r("SPLINTERS","x.xx.xx.","xx..x.x.","cv2>vco",_=Q,vco=N(70),vcoseq=.5,fm=.6,mod=M(58),lv=.5,ln=.2,tone=.9,bias=.75,fold=.45,foldseq=.5,l1=5,l2=7)
r("MISREAD","x...x..x",".x.x....","eg2>flip1 cv1>blend",_={**Q,"tempo":"1/16"},vco=N(43),vcoeg=.6,lv=.9,fold=.4,blend=.5,cut=C(500),cuteg=.75,cutseq=.5,res=.8)
r("SMALL MOTORS","xxxxxxxx","xxxxxxxx",_={**Q,"c1":.45,"c2":.45},vco=N(36),vcoseq=.6,mod=M(40),modseq=.8,lr=.6,lv=.4,fold=.3,foldeg=.6,l1=5,l2=7,trig=.45)
r("PACKET LOSS","x.x..x..","x..x.x..","trig2>reset",tempo="1/16t",eg1=D(.06),eg2=D(.08),c1=.6,c2=.5,r1=.6,r2=.6,vco=N(79),vcoeg=.4,fm=.3,mod=M(82),lv=.5,blend=.6,cut=C(4000),mode=1,res=.5)

family("DUB")     # sparse, deep, waiting for DELAY
U=dict(tempo="1/8",eg1=D(.3),eg2=D(.5))
r("CHORD IN THE FOG","...x....","......x.",_=U,vco=N(57),mod=M(64),modseq=1,lv=.45,lm=.45,lr=.2,fold=.3,foldeg=.6,order="wf",blend=1,cut=C(600),cuteg=.65,res=.4,r1=.2,r2=.2)
r("ECHO STAIR","x.......","...x..x.",_=U,vco=N(60),lv=.8,fold=.45,order="wf",blend=1,cut=C(400),cuteg=.72,res=.6,r1=.3,c1=.1,l1=7,tempo="1/16")
r("STONE SIREN","x.......","x.......",_={**U,"eg1":1,"eg2":1,"tempo":"1/2"},vco=N(62),vcoeg=.54,fm=.06,mod=H(3),modeg=.6,modseq=0,lv=.6,r1=.3,blend=.4,cut=C(1200),res=.3,l1=3,l2=5)
r("WAREHOUSE STAB","..x..x..",".....x..",_={**U,"tempo":"1/16"},vco=N(52),mod=M(59),modseq=0,lv=.8,lm=.6,fold=.4,bias=.62,blend=.7,cut=C(500),cuteg=.7,res=.5,r1=.15,trig=.3)
r("DAMP CORRIDOR","x..x....","....x..x",_=U,vco=N(45),lv=.7,ln=.15,tone=.2,blend=.8,cut=C(450),cuteg=.6,cutseq=.4,r2=.5,res=.7,mode=.3,r1=.25,l1=7)
r("ONE NOTE, MANY ROOMS","x..x..x.",".x...x..","cv2>blend",_=U,vco=N(50),lv=.9,fold=.4,foldseq=.8,r1=0,r2=.7,c2=.3,blend=.5,cut=C(700),res=.5,l1=8,l2=7)
r("LOW LAMP","x...x...","...x....",_={**U,"eg2":D(1)},vco=N(40),lv=.6,r1=.2,fold=.1,foldeg=.6,blend=.5,cut=C(300),cuteg=.62,res=.3,l1=5,c1=.1)

family("RITUAL")  # slow bars, odd lengths, low bells and drums together
Z=dict(tempo="1/4",eg1=D(.8),eg2=D(1.6))
r("OFFERING","x....","..x....",_=Z,vco=N(41),fm=.3,mod=M(53),lv=.7,fold=.2,foldeg=.62,r1=.25,r2=.3,l1=5,l2=7,spread=.3)
r("FOURTEEN YOUTHS","x.x.x.x","x..x..x",_={**Z,"tempo":"1/8","eg2":D(.6)},vco=N(52),vcoeg=.53,lv=.6,lr=.3,mod=M(57),r1=.3,r2=.3,l1=7,l2=7,c1=.1)
r("DOUBLE AXE","x...x...","x..x..x.","mvco>vcf eg1>vcwvca trig2>eg2",_={**Z,"tempo":"1/8"},vco=N(38),vcoeg=.58,mod=M(62),modseq=1,trig=0,lv=.9,fold=.3,foldeg=.62,blend=.45,cut=C(1800),res=.5,mode=.4,r1=.15,r2=.35,l1=8,l2=6,spread=.5)
r("BLACK SAILS","x.......","...x....",_={**Z,"eg1":1,"eg2":1},vco=N(36),fm=.4,mod=M(37),modseq=.3,lv=.8,fold=.3,foldeg=.65,bias=.35,r1=.2,order="wf",blend=.7,cut=C(500),cuteg=.6,res=.5,l1=3,l2=5)
r("PROCESSIONAL DRUM","x..x.","....x",_={**Z,"tempo":"1/8","eg1":D(.15),"eg2":D(.9)},vco=N(33),vcoeg=.64,lv=.8,lr=.2,mod=M(60),modseq=.3,r1=.12,l1=5,l2=5)
r("LABRYS","x.x..","x..x...",_=Z,vco=N(48),mod=M(55),lv=.4,lm=.4,lr=.4,fold=.25,foldeg=.6,r1=.3,r2=.3,l1=5,l2=7,blend=.3,cut=C(900),spread=.5)
r("HORNS OF CONSECRATION","x......","x....",_={**Z,"eg1":1,"eg2":1},vco=N(38),mod=M(45),lv=.9,lm=.7,fold=.45,foldeg=.6,bias=.6,order="wf",blend=1,cut=C(350),cuteg=.66,res=.3,r1=.2,r2=.2,l1=7,l2=5)

family("SEQUENCES") # melody first: clean voices, long lines, slow drift
W=dict(tempo="1/8",eg1=D(.4),eg2=D(.7))
r("ARIADNE","x.x.xx.x","x..x..x.",_=W,vco=N(60),lv=.45,fold=.06,r1=.4,c1=.12,l1=8,l2=7,trig=.3)
r("SIXTEEN STEPS HOME","x.xx.x.x",".xx.x..x",_={**W,"tempo":"1/16"},vco=N(57),lv=.5,fold=.18,foldeg=.6,r1=.42,chain=1,trig=.2)
r("CLOCK OF FIVE","x.xx.","x.x....",_={**W,"tempo":"1/16"},vco=N(67),lv=.45,fm=.1,mod=M(79),modseq=0,r1=.4,c1=.1,l1=5,l2=7)
r("PULSE WIDTH","xxxxxxxx","x...x...",_={**W,"tempo":"1/16","eg2":D(.3)},vco=N(45),lv=.8,lm=.2,mod=H(.25),modseq=0,fold=.6,order="wf",blend=.9,cut=C(900),cuteg=.6,cutseq=.3,res=.35,r1=.35,l1=7,c1=.06,trig=.35)
r("TWO HANDS","x.x.x.x.",".x.x.x.x",_=W,vco=N(60),mod=M(48),lv=.4,lm=.35,r1=.35,r2=.3,fold=.12,blend=.4,cut=C(1500),spread=.6,l1=6,l2=8)
r("WHISTLED","x..x.xx.","x.......",_={**W,"eg1":D(.1),"eg2":D(1)},vco=N(79),vcoeg=.48,lv=.4,fm=.04,mod=H(6),modseq=0,r1=.35,c1=.1,l1=7)
r("FORGETTING","x.xx.x.x","x..x....",_=W,vco=N(62),lv=.5,fold=.15,foldseq=.3,r1=.45,c1=.45,c2=.45,blend=.3,cut=C(1300),cuteg=.6,res=.3)
r("SPIRAL STAIR","xxxxxx..","x.x.x...","cv2>vco",_={**W,"tempo":"1/16"},vco=N(60),lv=.45,r1=.3,r2=.15,l1=6,l2=5,fold=.1,foldeg=.58)
r("UNDERTONES","x..x..x.","x.x..x..",_=W,vco=N(72),mod=M(48),modseq=1,lv=.35,lr=.5,lm=.3,r1=.3,r2=.3,blend=.5,cut=C(1000),cuteg=.6,res=.3,l1=7,l2=5)
r("LEAD THROUGH STONE","x.x.xxx.","..x.....",_={**W,"tempo":"1/16","eg2":D(.5)},vco=N(64),lv=1,fold=.35,foldeg=.62,order="wf",blend=1,cut=C(1200),cuteg=.6,res=.4,r1=.4,c1=.12,l1=7,trig=.2)

family("MAZES")   # the two sequencers clock, reset and turn one another
L=dict(tempo="1/16",eg1=D(.25),eg2=D(.5))
r("DEAD END","x.xx.x..","x....x..","trig2>reset",_=L,vco=N(55),lv=.6,fold=.2,foldeg=.62,r1=.45,c1=.2,l1=7,l2=8,trig=.25)
r("LEFT HAND RULE","x.x..x.x","x.x.x.x.","trig1>clk2 trig2>flip1",_=L,vco=N(57),mod=M(64),lv=.5,lm=.3,r1=.4,r2=.4,c1=.72,fold=.15,blend=.4,cut=C(1500),l1=7,l2=3,spread=.4)
r("FALSE WALL","x..x.x..",".x..x..x","cv1>blend mvco>fold",_=L,vco=N(48),mod=H(.7),modseq=.5,lv=.8,fold=.35,foldeg=.7,blend=.5,cut=C(700),cutseq=.5,res=.6,r1=.5,r2=.5,c2=.3,l1=5,l2=7)
r("SAME ROOM TWICE","x.xx...x","x..x.x..",_={**L,"tempo":"1/8"},vco=N(60),mod=M(60),lv=.4,lm=.4,chain=1,off=5,r1=.35,r2=.2,fold=.2,blend=.4,cut=C(1400),spread=.5)
r("BEAST NEARBY","x.......","x..x....","mvco>blend trig1>flip2",_={**L,"tempo":"1/8","eg1":D(.8),"eg2":D(1.5)},vco=N(31),vcoeg=.55,fm=.35,mod=H(5),modseq=.3,lv=1,ln=.2,tone=.1,fold=.45,foldeg=.65,blend=.5,cut=C(250),cuteg=.7,res=.6,r1=.2,r2=.6,c2=.4,l1=5)
r("SPOOL","x.x.x.x.","x..x..x.","trig1>clk2 eg1>cut",_=L,vco=N(69),lv=.6,fold=.2,order="fw",cut=C(700),cuteg=.68,res=.6,mode=.5,blend=.2,r1=.4,r2=.4,c1=.1,l1=8,l2=5)
r("WAX WINGS","x.x.xx..","x...x...","eg1>mod",tempo="1/8",vco=N(67),mod=M(43),modseq=0,fm=.3,lv=.45,r1=.4,fold=.1,foldseq=.3,c1=.2,blend=.3,cut=C(2500),l1=7,l2=6,eg1=D(1),eg2=D(1.2))
r("LONG WAY ROUND","x....x..","x.....x.","mvco>clk2",_={**L,"tempo":"1/8"},vco=N(52),mod=H(1.5),modseq=.5,lv=.6,fold=.3,foldseq=.6,r1=.35,r2=.6,c1=.2,c2=.2,blend=.5,cut=C(900),cutseq=.6,res=.6,l1=7,l2=8,eg2=D(1))

vols = {}
path = os.path.join(HERE, "knossos_volumes.txt")
if os.path.exists(path):
    for line in open(path):
        n, v = line.rsplit(" ", 1); vols[n] = float(v)
with open(os.path.join(HERE, "..", "src", "knossos_recipes.inc"), "w") as f:
    f.write("// Written by tools/knossos_recipes.py; append there, never reorder.\n")
    f.write("const char *const familyNames[] = {" + ", ".join('"%s"' % x for x in FAM) + "};\nconst Recipe recipes[] = {\n")
    seen = set()
    for fam, name, v, cab, bits in R:
        assert name not in seen, name; seen.add(name)
        full = FAM[fam] + " / " + name
        v[V.index("vol")] = vols.get(full, .6)
        f.write('{%d, "%s", {%s}, {%s}, {%d, %d}},\n' % (fam, name, ", ".join("%.6gf" % x if "." in "%.6g" % x or "e" in "%.6g" % x else "%.6g" % x for x in v), ", ".join(map(str, cab)), *bits))
    f.write("};\n")
print(len(R), "recipes in", len(FAM), "families")
