import os, re
from objcparse import classes
APP = {'HRAdvancedPropertiesWindowController','HRAppDelegate','HRAuthorizationWindowController','HRDocument','HRExportAccessoryViewController','HRHTTPRequestOperation','HRMainSplitViewDelegate','HROAuthManagerWindowController','HRPreferencesWindowController','HRRequestSplitViewDelegate','HRResponseViewController','HRWindowController','NSURLTransformer','OAuthParameter','OAuthToken','Request'}
SUPER = {
    'HRDocument': 'NSDocument',
    'HRWindowController': 'NSWindowController',
    'HRResponseViewController': 'NSViewController',
    'HRPreferencesWindowController': 'NSWindowController',
    'HROAuthManagerWindowController': 'NSWindowController',
    'HRAdvancedPropertiesWindowController': 'NSWindowController',
    'HRAuthorizationWindowController': 'NSWindowController',
    'HRExportAccessoryViewController': 'NSViewController',
    'HRAppDelegate': 'NSObject',
    'HRHTTPRequestOperation': 'AFHTTPRequestOperation',
    'HRMainSplitViewDelegate': 'NSObject',
    'HRRequestSplitViewDelegate': 'NSObject',
    'NSURLTransformer': 'NSValueTransformer',
    'OAuthToken': 'NSManagedObject',
    'OAuthParameter': 'NSObject',
    'Request': 'NSObject',
}
def objc_type(t):
    if t is None: return 'id'
    t=t.strip()
    if t.startswith('@"'):
        m=re.match(r'@"([^"]+)"',t); return (m.group(1) if m else 'id')+' *'
    if t=='@': return 'id'
    if t=='#': return 'Class'
    if t==':': return 'SEL'
    if t=='c': return 'BOOL'
    if t=='C': return 'unsigned char'
    if t=='i': return 'int'
    if t=='I': return 'unsigned int'
    if t=='s': return 'short'
    if t=='S': return 'unsigned short'
    if t=='l': return 'long'
    if t=='L': return 'unsigned long'
    if t=='q': return 'NSInteger'
    if t=='Q': return 'NSUInteger'
    if t=='f': return 'float'
    if t=='d': return 'double'
    if t=='B': return 'BOOL'
    if t=='v': return 'void'
    if t=='*': return 'char *'
    if t.startswith('^{'): return 'void *'
    if t.startswith('{'):
        name=t[1:].split('=')[0]
        return 'struct '+name if name else 'void *'
    if t.startswith('^'): return 'void *'
    return 'id'
def parse_prop(attr):
    # T@"NSString",&,N,VbaseURLString
    parts=attr.split(',')
    typ='id'; attrs=[]
    for p in parts:
        if p.startswith('T'): typ=objc_type(p[1:])
        elif p=='&': attrs.append('strong')
        elif p=='C': attrs.append('copy')
        elif p=='W': attrs.append('weak')
        elif p=='R': attrs.append('readonly')
        elif p=='N': attrs.append('nonatomic')
        elif p.startswith('G'): attrs.append('getter='+p[1:])
        elif p.startswith('S'): attrs.append('setter='+p[1:])
    # dedupe and order: nonatomic first
    out=[]
    for a in ['nonatomic','strong','copy','weak','readonly']:
        if a in attrs: out.append(a)
    out += [a for a in attrs if a not in out]
    return typ, out
def parse_method(name, types):
    # types like v32@0:8@16@24
    if not types: return None
    # split tokens by offset numbers
    toks=re.findall(r'([A-Za-z@#:^*.{}\\][^0-9]*)', types)
    # simpler: strip digits
    raw=re.sub(r'\d+','',types)
    # tokenize type encodings (rough)
    toks=re.findall(r'@\"[^\"]+\"|@\?|\^\{[^}]*\}|\^[A-Za-z@#:^*.]+|\{[^}]*\}|[A-Za-z@#:^*.]+', raw)
    if not toks: return None
    ret=objc_type(toks[0])
    args=toks[3:]  # skip self, _cmd
    has_args = ':' in name
    parts=name.split(':')
    if name.endswith(':'): parts=parts[:-1]
    if len(parts)==0: return None
    if len(parts)==1 and not has_args:
        return f'- ({ret}){parts[0]}'
    out=[]
    for i,part in enumerate(parts):
        at=objc_type(args[i]) if i < len(args) else 'id'
        if i==0: out.append(f'- ({ret}){part}:({at})arg{i}')
        else: out.append(f'{part}:({at})arg{i}')
    return ' '.join(out)
def gen_class(c, outdir):
    name=c['name']; sup=SUPER.get(name, c['supercls'] or 'NSObject')
    protos=', '.join(c['protos']) if c['protos'] else ''
    lines=[]
    lines.append('//')
    lines.append('//  %s.h' % name)
    lines.append('//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.')
    lines.append('//  This is not original source; method bodies are not recovered.')
    lines.append('//')
    lines.append('')
    lines.append('#import "RestedTypes.h"')
    if name == 'OAuthToken':
        lines.append('#import <CoreData/CoreData.h>')
    lines.append('')
    fwd=set()
    for n,t,o,al,s in c['ivars']:
        for m in re.findall(r'\b([A-Z][A-Za-z0-9_]+)\b', t or ''):
            if m not in ('NSString','NSArray','NSDictionary','NSNumber','NSURL','NSError','NSView','NSWindow','NSTextView','NSButton','NSImage','NSDate','NSData','NSObject','NSInteger','NSUInteger','BOOL','SEL','Class'):
                fwd.add(m)
    for pname, pattr in c['props']:
        t, attrs = parse_prop(pattr)
        for m in re.findall(r'\b([A-Z][A-Za-z0-9_]+)\b', t or ''):
            if m not in ('NSString','NSArray','NSDictionary','NSNumber','NSURL','NSError','NSView','NSWindow','NSTextView','NSButton','NSImage','NSDate','NSData','NSObject','NSInteger','NSUInteger','BOOL','SEL','Class'):
                fwd.add(m)
    if fwd:
        pass  # RestedTypes.h declares the app classes
    decl='@interface %s : %s' % (name,sup)
    if protos: decl += ' <%s>' % protos
    lines.append(decl)
    # ivars as comments
    if c['ivars']:
        lines.append('{')
        for n,t,o,al,s in c['ivars']:
            lines.append('    %-24s %s; // offset %s size %s' % (objc_type(t), n, o, s))
        lines.append('}')
    if c['props']:
        lines.append('')
        for pname, pattr in c['props']:
            if pname in ('hash','superclass','description','debugDescription'): continue
            typ,attrs=parse_prop(pattr)
            if not pname: continue
            lines.append('@property (%s) %s %s;' % (', '.join(attrs), typ.rstrip(), pname))
    inst=[parse_method(n,t) for n,t,i in c['inst']]
    cls=[parse_method(n,t) for n,t,i in c['cls']]
    if any(inst) or any(cls):
        lines.append('')
    for m in inst:
        if m: lines.append(m+';')
    for m in cls:
        if m: lines.append(('+ ' + m[2:].strip() + ';') if m.startswith('-') else ('+ ' + m + ';'))
    lines.append('')
    lines.append('@end')
    lines.append('')
    open(os.path.join(outdir,name+'.h'),'w').write('\n'.join(lines))
if __name__=='__main__':
    outdir='reconstructed/Headers'
    os.makedirs(outdir,exist_ok=True)
    cs=classes()
    for n,c in sorted(cs.items()):
        if n in APP: gen_class(c,outdir)
    print('generated', len([f for f in os.listdir(outdir) if f.endswith('.h')]), 'headers in', outdir)
