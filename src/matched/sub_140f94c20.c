// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x10, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z8(int,int,int,int,int,int,int,int);
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
C4 sub_140f94c20(int a0,const C24& z){ z8(1,1,1,1,1,1,1,1); gvC24(cond() ? C24() : z); { int q = cond() ? L48().x() : 0; sink(&q); } C4 res; if (cond() && L48().x()) use(1); { C24 v = cond() ? mkC24() : C24(); sink(&v); } I48 y; sink(&y); return res; }
