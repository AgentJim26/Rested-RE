import struct
p='Rested.app/Contents/MacOS/Rested'
d=open(p,'rb').read()
def u32(o): return struct.unpack('<I',d[o:o+4])[0]
def u64(o): return struct.unpack('<Q',d[o:o+8])[0]
segs=[]; secmap={}
magic,cputype,cpusub,filetype,ncmds,sizeofcmds,flags,res=struct.unpack('<IiiIIIII',d[:32])
off=32
for i in range(ncmds):
    cmd,sz=struct.unpack('<II',d[off:off+8])
    if cmd==0x19:
        segname,vmaddr,vmsize,fileoff,filesize,maxprot,initprot,nsects,sgflags=struct.unpack('<16sQQQQIIII',d[off+8:off+72])
        segs.append((segname.rstrip(b'\0').decode(),vmaddr,vmsize,fileoff,filesize))
        soff=off+72
        for s in range(nsects):
            sectname,sg,addr,size,soff2,align,reloff,nreloc,secflags,r1,r2,r3=struct.unpack('<16s16sQQIIIIIIII',d[soff:soff+80])
            secmap[sectname.rstrip(b'\0').decode()]=(addr,size,soff2,secflags)
            soff+=80
    off+=sz
def vm2off(a):
    for name,vmaddr,vmsize,fileoff,filesize in segs:
        if vmaddr<=a<vmaddr+vmsize: return fileoff+(a-vmaddr)
    return None
def cstr(a):
    o=vm2off(a)
    if o is None: return None
    e=d.find(b'\0',o)
    try: return d[o:e].decode('utf-8','replace')
    except: return None
def parse_methods(ml):
    if not ml: return []
    o=vm2off(ml); entsz=u32(o); cnt=u32(o+4); res=[]
    if entsz<24: return res
    for i in range(cnt):
        e=o+8+i*entsz
        if e+24>len(d): break
        res.append((cstr(u64(e)), cstr(u64(e+8)), u64(e+16)))
    return res
def parse_ivars(il):
    if not il: return []
    o=vm2off(il); entsz=u32(o); cnt=u32(o+4); out=[]
    if entsz<32: return out
    for i in range(cnt):
        e=o+8+i*entsz
        if e+32>len(d): break
        offp=u64(e); name=u64(e+8); typ=u64(e+16); align=u32(e+24); size=u32(e+28)
        offv=None
        try: offv=u32(vm2off(offp)) if offp else None
        except: offv=str(hex(offp))
        out.append((cstr(name),cstr(typ),offv,align,size))
    return out
def parse_props(pl):
    if not pl: return []
    o=vm2off(pl); entsz=u32(o); cnt=u32(o+4); out=[]
    if entsz<16: return out
    for i in range(cnt):
        e=o+8+i*entsz
        if e+16>len(d): break
        out.append((cstr(u64(e)), cstr(u64(e+8))))
    return out
def parse_protocols(ptrs):
    out=[]
    for pr in ptrs:
        if not pr: continue
        try:
            o=vm2off(pr); out.append(cstr(u64(o+8)))
        except Exception:
            out.append('<?>')
    return out
def class_name_from_class(cl):
    o=vm2off(cl); data=u64(o+32); ro=vm2off(data & ~7); return cstr(u64(ro+24))
def parse_class(a):
    o=vm2off(a); isa,supercls,cache,vtable,data=struct.unpack('<QQQQQ',d[o:o+40]); ro=vm2off(data & ~7)
    rflags,inststart,instsize,resv=struct.unpack('<IIII',d[ro:ro+16]); ivarlayout,name,baseMethods,baseProtocols,ivars,weaklayout,baseProps=struct.unpack('<QQQQQQQ',d[ro+16:ro+72])
    inst=parse_methods(baseMethods); cls=[]
    if isa:
        try:
            mo=vm2off(isa); mdata=u64(mo+32); mro=vm2off(mdata & ~7); mname=u64(mro+24); mc=u64(mro+32); cls=parse_methods(mc)
        except: pass
    proto_ptrs=[]
    if baseProtocols:
        try:
            po=vm2off(baseProtocols); cnt=u64(po); proto_ptrs=[u64(po+8+8*i) for i in range(cnt)]
        except Exception:
            pass
    return dict(name=cstr(name),
                supercls=class_name_from_class(supercls) if supercls else None,
                inst=inst, cls=cls, addr=a,
                ivars=parse_ivars(ivars), props=parse_props(baseProps),
                protos=parse_protocols(proto_ptrs), instsize=instsize)
def classes():
    cl_addr,cl_size,cl_off,cl_flags=secmap['__objc_classlist']; out={}
    for i in range(cl_size//8):
        c=parse_class(u64(cl_off+8*i)); out[c['name']]=c
    return out
