// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$8 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct C64{char a[64]; C64(); C64(int); C64(const C64&); ~C64(); int x(); void v(); const char* p();}; void gC64(const C64&); void gvC64(C64); C64 mkC64();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
C2 sub_140f96c70(bool c0,bool c1,bool c2,int a0,int a1,int a2,const I56& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[64]; sink(pad); C64 o0; sink(&o0); { C8 v = c0 ? mkC8() : C8(); sink(&v); } gvI56(c1 ? I56() : z); C2 res; c2 ? I56().v() : (void)0; use(i0); return res; }
