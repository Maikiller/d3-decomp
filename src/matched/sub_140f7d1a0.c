// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x4, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
void z5(int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
void sub_140f7d1a0(bool c0,bool c1,int a0,int a1,int a2,const I8& z){ C2 o0; sink(&o0); C24 o1; sink(&o1); z5(1,1,1,1,1); gC2(c0 ? mkC2() : C2()); c1 ? I8().v() : (void)0; }
