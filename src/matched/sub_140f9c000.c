// funclet de unwind EH: destrutor condicional, flag [rbp+0x24] bit 0x1, objeto via mov [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$0 (.text$x) do pai sintetico abaixo
void sink(void*);
int cond();
void usep(const void*);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct K_p1_8950{int m; C1 sub_140f9c000(int a0,const C1& z);}; C1 K_p1_8950::sub_140f9c000(int a0,const C1& z){ int i0=cond(); sink(&i0); char pad[16]; sink(pad); C1 res; { const C1& v = cond() ? mkC1() : z; usep(&v); }  return res; }
