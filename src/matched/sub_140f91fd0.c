// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x2, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
void z5(int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
I8 sub_140f91fd0(int a0,int a1,int a2,const L24& z){ char pad[80]; sink(pad); I80 o0; sink(&o0); I8 res; z5(1,1,1,1,1); cond() ? L24().v() : (void)0; cond() ? L24().v() : (void)0; if (cond() || C1().x()) use(); use2(cond() ? C1().x() : 0, cond() ? C1().x() : 0); return res; }
