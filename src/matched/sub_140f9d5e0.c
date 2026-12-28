// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via mov [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
int cond();
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
struct K_p1_10962{int m; I8 sub_140f9d5e0(int a0,int a1,const C4& z);}; I8 K_p1_10962::sub_140f9d5e0(int a0,int a1,const C4& z){ gC4(cond() ? C4() : z); I8 res; use(a1); return res; }
