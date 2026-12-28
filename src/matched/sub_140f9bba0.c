// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via mov [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void z5(int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct K_p2_3968{int m; L48 sub_140f9bba0(int a0,int a1,const C2& z);}; L48 K_p2_3968::sub_140f9bba0(int a0,int a1,const C2& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z5(1,1,1,1,1); L48 res; { const C2& v = cond() ? mkC2() : z; usep(&v); } use(a0); return res; }
