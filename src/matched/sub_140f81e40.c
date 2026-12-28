// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x2, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
void z6(int,int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
void sub_140f81e40(bool c0,bool c1,int a0,int a1,int a2,const I20& z){ C2 o0; sink(&o0); z6(1,1,1,1,1,1); { I20 v = c0 ? mkI20() : I20(); sink(&v); } { I20 v = c1 ? mkI20() : I20(); sink(&v); } C2 y; sink(&y); }
