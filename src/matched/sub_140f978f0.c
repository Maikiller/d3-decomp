// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via mov [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
C80 sub_140f978f0(int a0,int a1,int a2,const I72& z){ C80 res; gC2(cond() ? C2(1) : C2(2)); return res; }
