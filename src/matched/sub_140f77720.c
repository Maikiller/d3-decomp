// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via mov [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
struct K_p1_9143{int m; I16 sub_140f77720(int a0,int a1,int a2,const I16& z);}; I16 K_p1_9143::sub_140f77720(int a0,int a1,int a2,const I16& z){ int i0=cond(); sink(&i0); I16 res; { int q = cond() ? I16().x() : 0; sink(&q); } gI16(cond() ? mkI16() : I16()); gI16(cond() ? mkI16() : I16()); gI16(cond() ? mkI16() : I16()); use(a0);use(a1);use(a2); return res; }
