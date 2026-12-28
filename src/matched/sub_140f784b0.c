// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via mov [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
struct K_p1_6743{int m; I4 sub_140f784b0(const I4& z);}; I4 K_p1_6743::sub_140f784b0(const I4& z){ int i0=cond(); sink(&i0); use(cond() ? I4().x() : 0); I4 res; use(cond() ? I4().x() : 0); gI4(cond() ? mkI4() : I4());  return res; }
