// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x8, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void use2(int,int);
void z5(int,int,int,int,int);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
C8 sub_140f9e710(bool c0,bool c1,int a0,const C16& z){ C8 res; int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[16]; sink(pad); I80 o0; sink(&o0); z5(1,1,1,1,1); use2(c0 ? C80().x() : 0, cond() ? C80().x() : 0); gvC16(c1 ? C16() : z); return res; }
