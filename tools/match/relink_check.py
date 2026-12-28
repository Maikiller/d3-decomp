#!/usr/bin/env python3
# Phase 4 — relink pilot (reference resolver).
# Proves whether, given the symbol map (VA of each target), resolving the relocations
# of OUR .obj reproduces the final bytes of the original -> STRUCT becomes EXACT.
#
# Usage: relink_check.py <obj> <va_hex> <size> [--symmap arq] [--orig exe]
# Resolves only VA-encoded symbols (sub_/f_/g_/d_/i_/...<9 hex>); others via --symmap
# ("name,0xVA" lines). Compares the <size> resolved bytes with the original at the VA.
import sys, struct, os, re, argparse

IB = 0x140000000
# matches the VA both in a plain name (sub_1400fe0f0) and in a C++ mangle (?sub_1400fe0f0@@...)
RE_VA = re.compile(r'_(1[0-9a-fA-F]{8})(?:@|$)')

# IMAGE_REL_AMD64_*
ABSOLUTE=0; ADDR64=1; ADDR32=2; ADDR32NB=3
REL32=4; REL32_1=5; REL32_2=6; REL32_3=7; REL32_4=8; REL32_5=9

def sym_va(name, symmap):
    if name in symmap: return symmap[name]
    m = RE_VA.search(name)
    if m: return int(m.group(1), 16)
    return None

def parse_coff(data):
    machine, nsec, _ts, psym, nsym, optsz, _ch = struct.unpack_from('<HHIIIHH', data, 0)
    secoff = 20 + optsz
    secs = []
    for i in range(nsec):
        o = secoff + i*40
        name = data[o:o+8].rstrip(b'\x00').decode('latin1')
        vs, va, rs, prd, prel, pln, nrel, nln = struct.unpack_from('<IIIIIIHH', data, o+8)
        chars = struct.unpack_from('<I', data, o+36)[0]
        secs.append(dict(idx=i+1, name=name, rawsize=rs, praw=prd, preloc=prel, nreloc=nrel))
    # string table (after symbols)
    stroff = psym + nsym*18
    def symname(raw):
        if raw[:4] == b'\x00\x00\x00\x00':
            off = struct.unpack_from('<I', raw, 4)[0]
            end = data.index(b'\x00', stroff+off)
            return data[stroff+off:end].decode('latin1')
        return raw.rstrip(b'\x00').decode('latin1')
    syms = [None]*nsym          # indexed by the RAW index (includes aux slots)
    i = 0
    while i < nsym:
        o = psym + i*18
        raw = data[o:o+18]
        name = symname(raw[:8])
        value, secnum, typ, scl, naux = struct.unpack_from('<IhHBB', raw, 8)
        syms[i] = dict(name=name, value=value, sec=secnum)
        i += 1 + naux
    return secs, syms

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('obj'); ap.add_argument('va'); ap.add_argument('size', type=int)
    ap.add_argument('--symmap'); ap.add_argument('--orig', default=os.environ.get('D3_ORIG','D3_280_x64.exe'))
    ap.add_argument('--writebin')   # path to write the .bin (original bytes) on EXACT-RELINK
    ap.add_argument('--auto', action='store_true')  # derives the VA of non-VA refs from the original (with a consistency guard)
    a = ap.parse_args()
    func_va = int(a.va, 16)
    size = a.size
    symmap = {}
    if a.symmap and os.path.exists(a.symmap):
        for ln in open(a.symmap):
            ln=ln.strip()
            if not ln or ',' not in ln: continue
            n,v = ln.split(',',1); symmap[n.strip()] = int(v.strip(),16)
    data = open(a.obj,'rb').read()
    secs, syms = parse_coff(data)
    # finds the .text$mn (or .text) section and the offset of our function
    sub = 'sub_%x' % func_va
    fsym = next((s for s in syms if s and s['name']==sub), None)
    if fsym is None:
        # fallback: 1st function in .text
        fsym = next((s for s in syms if s and s['sec']>0 and secs[s['sec']-1]['name'].startswith('.text')), None)
    if fsym is None:
        print('FAIL no_func_symbol'); return 3
    sec = secs[fsym['sec']-1]
    raw = data[sec['praw']:sec['praw']+sec['rawsize']]
    foff = fsym['value']            # offset of the function in the section
    ours = bytearray(raw[foff:foff+size])
    # reads the original FIRST (auto-mode derives VA from it)
    base = open(a.orig,'rb').read()
    e = struct.unpack_from('<I', base, 0x3c)[0]
    nsec = struct.unpack_from('<H', base, e+6)[0]
    optsz = struct.unpack_from('<H', base, e+20)[0]
    sizeofimage = struct.unpack_from('<I', base, e+24+56)[0]
    sb = e+24+optsz
    pe_secs=[]
    for i in range(nsec):
        o=sb+i*40; vs,va,rs,rp=struct.unpack_from('<IIII', base, o+8); pe_secs.append((va,vs,rp,rs))
    def rva2off(rv):
        for va,vs,rp,rs in pe_secs:
            if va<=rv<va+max(vs,rs): return rp+(rv-va)
        return None
    foff_orig = rva2off(func_va - IB)
    orig = base[foff_orig:foff_orig+size]
    # applies relocations that fall inside our function
    unresolved = []
    applied = []
    auto_syms = {}          # name -> derived VA (intra-function consistency guard)
    auto_conflict = []
    def inrange(v): return IB <= v < IB+sizeofimage
    for r in range(sec['nreloc']):
        ro = sec['preloc'] + r*10
        rva, sidx, rtyp = struct.unpack_from('<IIH', data, ro)
        if not (foff <= rva < foff+size): continue
        sname = syms[sidx]['name']
        tgt = sym_va(sname, symmap)
        site = rva - foff
        if tgt is None and a.auto and site+4 <= size:
            # derives the target VA from the displacement stored in the ORIGINAL at this site
            if rtyp in (REL32,REL32_1,REL32_2,REL32_3,REL32_4,REL32_5):
                odisp = struct.unpack_from('<i', orig, site)[0]
                addend = struct.unpack_from('<i', ours, site)[0]
                dtgt = odisp - addend + (func_va + site + rtyp)
            elif rtyp == ADDR64 and site+8 <= size:
                oval = struct.unpack_from('<Q', orig, site)[0]
                addend = struct.unpack_from('<Q', ours, site)[0]
                dtgt = oval - addend
            elif rtyp == ADDR32NB:
                oval = struct.unpack_from('<I', orig, site)[0]
                addend = struct.unpack_from('<i', ours, site)[0]
                dtgt = oval + IB - addend
            elif rtyp == ADDR32:
                oval = struct.unpack_from('<I', orig, site)[0]
                addend = struct.unpack_from('<i', ours, site)[0]
                dtgt = (oval - addend) | IB
            else:
                dtgt = None
            if dtgt is not None and inrange(dtgt):
                if sname in auto_syms and auto_syms[sname] != dtgt:
                    auto_conflict.append('%s:%x!=%x'%(sname,auto_syms[sname],dtgt))
                auto_syms[sname] = dtgt
                tgt = dtgt
        if tgt is None:
            unresolved.append(sname); continue
        if rtyp in (REL32,REL32_1,REL32_2,REL32_3,REL32_4,REL32_5):
            addend = struct.unpack_from('<i', ours, site)[0]   # COFF: addend stored in the field
            field_va = func_va + site
            next_va = field_va + rtyp            # 4 + (rtyp-4)
            val = tgt + addend - next_va
            struct.pack_into('<i', ours, site, val)
            applied.append((sname, hex(tgt), 'REL%d+%d'%(rtyp,addend), val))
        elif rtyp == ADDR64:
            addend = struct.unpack_from('<Q', ours, site)[0]
            struct.pack_into('<Q', ours, site, tgt+addend)
            applied.append((sname, hex(tgt), 'ADDR64', tgt+addend))
        elif rtyp == ADDR32NB:
            addend = struct.unpack_from('<i', ours, site)[0]
            struct.pack_into('<I', ours, site, (tgt-IB+addend) & 0xffffffff)
            applied.append((sname, hex(tgt), 'ADDR32NB', tgt-IB+addend))
        elif rtyp == ADDR32:
            addend = struct.unpack_from('<i', ours, site)[0]
            struct.pack_into('<I', ours, site, (tgt+addend) & 0xffffffff)
            applied.append((sname, hex(tgt), 'ADDR32', tgt+addend))
        else:
            unresolved.append('%s(type %d)'%(sname,rtyp))
    ok = bytes(ours)==bytes(orig)
    # in auto-mode, a consistency conflict invalidates the match (source used 1 symbol for 2 VAs)
    if a.auto and auto_conflict:
        ok = False
    if ok and a.writebin and not unresolved:
        open(a.writebin,'wb').write(bytes(orig))
    tag = 'EXACT-RELINK' if ok else 'DIFERE'
    if a.auto and auto_syms: tag = ('AUTO-RELINK' if ok else tag)
    print('%s %s (%d bytes) relocs_aplicadas=%d nao_resolvidas=%d' % (
        tag, a.va, size, len(applied), len(unresolved)))
    for s,t,ty,v in applied: print('  reloc %-16s -> %s %s val=%d' % (s,t,ty,v))
    if auto_syms: print('  AUTO-SYMMAP:', ', '.join('%s=0x%x'%(k,v) for k,v in auto_syms.items()))
    if auto_conflict: print('  AUTO-CONFLITO:', ', '.join(auto_conflict))
    if unresolved: print('  UNRESOLVED:', ', '.join(unresolved))
    if not ok:
        # shows the first diverging byte
        for i,(x,y) in enumerate(zip(ours,orig)):
            if x!=y: print('  1o diff @+%d: nosso=%02x orig=%02x' % (i,x,y)); break
        print('  nosso:', bytes(ours).hex())
        print('  orig :', bytes(orig).hex())
    return 0 if ok else 2

if __name__=='__main__':
    sys.exit(main())
