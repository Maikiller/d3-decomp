# asm-diff endurecido e simetrico entre .obj (nosso) e exe linkado (original).
#  - Saltos/controle INTERNOS batem byte-exato (mesmo layout -> mesmo alvo absoluto).
#  - Ref EXTERNA e normalizada p/ 'T' e contada:
#     * original (linkado): alvo FORA de [va,end) = externo.
#     * nosso (.obj, nao linkado): rel32/rel8 ainda zerado -> alvo == proxima
#       instrucao (disp 0) = placeholder de relocacao = externo.
#  - [rip+disp] (ref a dado/global) sempre normalizado e contado.
# Saida: EXACT (0 ref externa = byte-identico provado) | STRUCT ext=N | NOMATCH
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
        if mn in BR and '[' not in op:   # só branch DIRETO; indireto ([rax+d]/[rip+X]) compara byte-exato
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
