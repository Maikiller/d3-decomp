// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x2, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
int sub_140f84800(int a0,int a1,const L8& z){ if (cond() && C1().x()) use(1); gvL8(cond() ? L8() : z); use2(cond() ? L8().x() : 0, cond() ? L8().x() : 0); gC1(cond() ? C1(1) : C1(2)); C24 y; sink(&y); return cond(); }
