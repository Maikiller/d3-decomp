// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
void sub_140f97da0(int a0,int a1,int a2,const C48& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I16 o0; sink(&o0); I16 o1; sink(&o1); z5(1,1,1,1,1); { int q = cond() ? C16().x() : 0; sink(&q); } I80 y; sink(&y); }
