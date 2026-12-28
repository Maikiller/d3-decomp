// EH unwind funclet: conditional destructor, flag [rbp+0x28] bit 0x1, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
int sub_140f755a0(int a0,int a1,int a2,const L24& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I24 o0; sink(&o0); C24 o1; sink(&o1); if (cond() || L24().x()) use(); use(i0); return cond(); }
