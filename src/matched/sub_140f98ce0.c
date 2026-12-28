// funclet de unwind EH: destrutor condicional, flag [rbp+0x20] bit 0x1, objeto via mov [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$0 (.text$x) do pai sintetico abaixo
void use(int);
void use();
void sink(void*);
int cond();
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct K_p1_6406{int m; L16 sub_140f98ce0(bool c0,int a0,const L16& z);}; L16 K_p1_6406::sub_140f98ce0(bool c0,int a0,const L16& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); L16 res; gL16(c0 ? mkL16() : L16()); use(a0); return res; }
