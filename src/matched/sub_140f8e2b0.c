// EH unwind funclet: conditional destructor, flag [rbp+0x28] bit 0x1, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
I16 sub_140f8e2b0(bool c0,int a0,int a1,int a2,const C2& z){ I16 res; int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); { C2 v = c0 ? mkC2() : C2(); sink(&v); } C2 y; sink(&y); return res; }
