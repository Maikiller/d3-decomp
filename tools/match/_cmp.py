# hardened and symmetric asm-diff between .obj (ours) and linked exe (original).
#  - INTERNAL jumps/control match byte-exact (same layout -> same absolute target).
#  - EXTERNAL ref is normalized to 'T' and counted:
#     * original (linked): target OUTSIDE [va,end) = external.
#     * ours (.obj, not linked): rel32/rel8 still zeroed -> target == next
#       instruction (disp 0) = relocation placeholder = external.
#  - [rip+disp] (ref to data/global) always normalized and counted.
# Output: EXACT (0 external refs = byte-identical proven) | STRUCT ext=N | NOMATCH
import sys,re,capstone
orig=bytes.fromhex(sys.argv[1]); ours=bytes.fromhex(sys.argv[2]); va=int(sys.argv[3],16)
orig=orig.rstrip(b'\xcc').rstrip(b'\x90').rstrip(b'\xcc')
ours=ours.rstrip(b'\xcc').rstrip(b'\x90').rstrip(b'\xcc')
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
BR={'call','jmp','je','jne','jg','jge','jl','jle','ja','jae','jb','jbe','js','jns',
    'jo','jno','jp','jnp','jcxz','jecxz','jrcxz','loop','loope','loopne'}
def norm(code,ours_side):
    out=[]; ext=0; end=va+len(code)
    for i in md.disasm(code,va):
        op=i.op_str; mn=i.mnemonic; nxt=i.address+i.size
        if '[rip' in op:
            op=re.sub(r'\[rip[^\]]*\]','[rip+X]',op); ext+=1
        if mn in BR and '[' not in op:   # only DIRECT branch; indirect ([rax+d]/[rip+X]) compares byte-exact
            m=re.search(r'0x([0-9a-f]+)',op)
            if m:
                T=int(m.group(1),16)
                is_ext = (T==nxt) if ours_side else (not (va<=T<end))
                if is_ext:
                    op=re.sub(r'0x[0-9a-f]+','T',op); ext+=1
        out.append(mn+' '+op)
    return out,ext
a,ea=norm(orig,False); b,eb=norm(ours,True)
if a and a==b: print("EXACT" if ea==0 else "STRUCT ext=%d"%ea)
else: print("NOMATCH")
