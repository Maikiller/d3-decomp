// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
int sub_140f91fa0(bool c0,int a0,int a1,const I8& z){ char pad[24]; sink(pad); C2 o0; sink(&o0); I72 o1; sink(&o1); z6(1,1,1,1,1,1); gI8(c0 ? I8(1) : I8(2)); C1 y; sink(&y); return cond(); }
