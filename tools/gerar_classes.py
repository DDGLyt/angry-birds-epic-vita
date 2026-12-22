import re,sys
from UnityPy.helpers.Tpk import get_typetree_node
V=(6000,3,5,2)
IDS=[1,4,20,21,23,28,33,43,48,49,54,64,65,74,81,82,83,84,91,95,96,108,111,115,120,128,135,137,142,147,198,199,94,141]
P={'bool':'u8','UInt8':'u8','SInt8':'i8','char':'i8','SInt16':'i16','short':'i16','UInt16':'u16','unsigned short':'u16','int':'i32','SInt32':'i32','unsigned int':'u32','UInt32':'u32','Type*':'i32','SInt64':'i64','long long':'i64','UInt64':'u64','unsigned long long':'u64','FileSize':'u64','float':'float','double':'double'}
H={'Vector2f':'V2','Vector3f':'V3','Vector4f':'V4','Quaternionf':'Q4','ColorRGBA:4':'Col','Matrix4x4f':'M4'}
out=[]; done={}; names={}
al=lambda n: bool((n.m_MetaFlag or 0)&0x4000)
KW={'default','template','class','new','delete','operator','union','enum','register','auto','float','int'}
def san(s):
    s=re.sub(r'\W+','_',s).strip('_'); s='_'+s if s[0].isdigit() else s
    return s+'_' if s in KW else s
def sig(n): return (n.m_Type,n.m_Name,al(n),tuple(sig(c) for c in n.m_Children))
def refs(t): return 'Obj*' in t or t in hasref
hasref=set()
def ty(n):
    t=n.m_Type; c=n.m_Children
    if t in P: return P[t]
    if t=='string': return 'std::string'
    if t=='TypelessData': return 'std::vector<u8>'
    if t.startswith('PPtr<'): return 'Obj*'
    if t in H: return H[t]
    if t=='ColorRGBA' and len(c)==4: return 'Col'
    if t=='map' : return 'std::vector<%s>'%ty(c[0].m_Children[1])
    if c and c[0].m_Type=='Array': return 'std::vector<%s>'%ty(c[0].m_Children[1])
    if t=='Array': return 'std::vector<%s>'%ty(c[1])
    return struct(n)
def struct(n,name=None):
    k=(n.m_Type,tuple(sig(c) for c in n.m_Children))
    if name is None and k in done: return done[k]
    b=name or 'S_'+san(n.m_Type); x=b; i=1
    while x in names: i+=1; x=b+str(i)
    names[x]=1
    if name is None: done[k]=x
    fs=[(ty(c),san(c.m_Name),c) for c in n.m_Children]
    used={}
    g=[]
    for t,f,c in fs:
        if f in used: used[f]+=1; f+=str(used[f])
        else: used[f]=1
        g.append((t,f,c))
    if any(refs(t) or any(h in t for h in hasref) for t,_,_ in g): hasref.add(x)
    s='struct %s {\n'%x+''.join('    %s %s%s;\n'%(t,f,'{}' if not t.startswith('std') and not t.startswith('S_') else '') for t,f,_ in g)+'};\n'
    s+='inline void rd(Rd&r,%s&v){'%x
    for t,f,c in g:
        s+='rd(r,v.%s);'%f
        a=al(c) or (c.m_Children and c.m_Children[0].m_Type=='Array' and al(c.m_Children[0]))
        if t=='std::string': a=True
        if a: s+='r.al();'
    s+='}\n'
    rr=[f for t,f,_ in g if refs(t) or any(h in t for h in hasref if h!=x)]
    s+='template<class F> void refs(%s&%s,F&%s){'%(x,'v' if rr else '','f' if rr else '')+''.join('refs(v.%s,f);'%f for f in rr)+'}\n'
    out.append(s); return x
tab=[]
for i in IDS:
    n=get_typetree_node(i,V); tab.append((i,n.m_Type)); struct(n,'N_'+n.m_Type)
open(sys.argv[1],'w',newline='\n').write('#pragma once\n#include "base.h"\n'+''.join(out)+'#define NATIVE_CLASSES(X) '+' '.join('X(%d,%s)'%t for t in tab)+'\n')
print(len(out),'estruturas'); 
