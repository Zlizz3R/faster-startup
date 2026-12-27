# winmm-functions.py : writes winmm-functions.asm, .def and .h: every function of Windows' own winmm.dll, handed on to it, so that our early part can lie beside
# the launcher's program under that name. Run it from this folder; the three files are in the source, so building does not need Python.
import struct
d=open('C:/Windows/System32/winmm.dll','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24; so=o+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,so+40*i+8) for i in range(n)]; off=lambda r: next(r-va+rp for vs,va,rs,rp in S if va<=r<va+max(vs,rs))
e=off(struct.unpack_from('<I',d,o+112)[0]); base,nf,nn,af,an,ao=struct.unpack_from('<IIIIII',d,e+16); L={}
for i in range(nn):
    p=off(struct.unpack_from('<I',d,off(an)+4*i)[0]); L[struct.unpack_from('<H',d,off(ao)+2*i)[0]+base]=d[p:d.index(b'\0',p)].decode()
F=sorted(L.items())+[(k+base,None) for k in range(nf) if k+base not in L and struct.unpack_from('<I',d,off(af)+4*k)[0]]
w=lambda f,t: open(f,'w',newline='\n').write(t)
w('winmm-functions.asm',"; made by winmm-functions.py: each function of winmm.dll jumps to Windows' own\nEXTERN winmm_functions:QWORD\n.code\n"+''.join('w%d PROC\n    jmp QWORD PTR [winmm_functions+%d]\nw%d ENDP\n'%(i,8*i,i) for i in range(len(F)))+'END\n')
w('winmm-functions.def','; made by winmm-functions.py\nEXPORTS\n'+''.join('    %s=w%d @%d%s\n'%(x or 'number%d'%k,i,k,'' if x else ' NONAME') for i,(k,x) in enumerate(F)))
w('winmm-functions.h','// made by winmm-functions.py: the names of the functions of winmm.dll, in the order of winmm-functions.asm\nconst char* const kWinmm[] = {\n'+''.join('    %s,\n'%('"%s"'%x if x else 'reinterpret_cast<const char*>(%d)'%k) for k,x in F)+'};\n')
print(len(F),'functions,',sum(x is None for _,x in F),'by number only')
