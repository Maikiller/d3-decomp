// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x2, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
void z5(int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
void sub_140f9e330(bool c0,int a0,int a1,int a2,const C1& z){ C2 o0; sink(&o0); I24 o1; sink(&o1); z5(1,1,1,1,1); gC1(c0 ? C1(1) : C1(2)); }
