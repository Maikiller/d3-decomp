// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x10, object via mov [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
C2 sub_140f9c3d0(const I8& z){ int i0=cond(); sink(&i0); z6(1,1,1,1,1,1); gI8(cond() ? I8(1) : I8(2)); gI8(cond() ? I8(1) : I8(2)); C2 res; gI8(cond() ? I8(1) : I8(2)); return res; }
