// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x4, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
int sub_140f97140(int a0,const C1& z){ int i0=cond(); sink(&i0); C24 o0; sink(&o0); I12 o1; sink(&o1); z6(1,1,1,1,1,1); gC1(cond() ? C1() : z); cond() && I16().x(); { C1 v = cond() ? mkC1() : C1(); sink(&v); } return cond(); }
