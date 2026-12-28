// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x40, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$8 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
I16 sub_140f961d0(int a0,int a1,const C4& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); I16 res; { C4 v = cond() ? mkC4() : C4(); sink(&v); } { C4 v = cond() ? mkC4() : C4(); sink(&v); } { C4 v = cond() ? mkC4() : C4(); sink(&v); } use(i0); return res; }
