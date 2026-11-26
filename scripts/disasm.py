import sys, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64
from objcparse import d, vm2off, cstr, secmap
md=Cs(CS_ARCH_X86, CS_MODE_64); md.detail=False
def region(a):
    for n,(addr,size,off,fl) in secmap.items():
        if addr<=a<addr+size: return n
    return '?'
def read_ptr(o):
    try: return struct.unpack('<Q',d[o:o+8])[0]
    except: return 0
def annotate(ins):
    extra=''
    # rip-relative
    try:
        ops=ins.operands
    except Exception:
        ops=[]
    if 'rip' in ins.op_str:
        import re
        m=re.search(r'\[rip \+ (0x[0-9a-f]+)\]', ins.op_str)
        if m:
            tgt=ins.address+ins.size+int(m.group(1),16)
            sec=region(tgt)
            extra=f'  ; -> {sec} {tgt:#x}'
            s=cstr(tgt)
            if s and sec in ('__cstring','__objc_methname','__objc_classname','__objc_methtype'):
                extra+=f' "{s}"'
            elif sec=='__objc_selrefs':
                p=read_ptr(vm2off(tgt)); s2=cstr(p) if p else None
                if s2: extra+=f' sel={s2}'
            elif sec=='__objc_classrefs':
                p=read_ptr(vm2off(tgt))
                # classref points to class_t? deref data->name
                try:
                    o=vm2off(p); data=read_ptr(o+32); ro=vm2off(data & ~7); nm=cstr(read_ptr(ro+24)); extra+=f' cls={nm}'
                except Exception: pass
            elif sec=='__objc_protorefs':
                p=read_ptr(vm2off(tgt)); s2=cstr(read_ptr(vm2off(p)+8)) if p else None
                if s2: extra+=f' proto={s2}'
            elif sec=='__cfstring':
                # __cfstring struct: isa, flags, cstring ptr
                p=read_ptr(vm2off(tgt)+16); s2=cstr(p) if p else None
                if s2: extra+=f' cfstr="{s2}"'
    return extra
def dis(name, addr, maxbytes=1200):
    off=vm2off(addr); code=d[off:off+maxbytes]
    print(f'\n===== {name} @ {addr:#x} ({region(addr)}) =====')
    for ins in md.disasm(code, addr):
        print(f'{ins.address:#08x}: {ins.mnemonic:8s} {ins.op_str:48s}{annotate(ins)}')
        if ins.mnemonic in ('ret','jmp') and ins.address>addr+4: break
if __name__=='__main__':
    import json
    from objcparse import classes
    cs=classes()
    print(dis(sys.argv[1], int(sys.argv[2],16)))
