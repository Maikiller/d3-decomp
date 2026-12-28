// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
C20 sub_140f945f0(bool c0,const C80& z){ int i0=cond(); sink(&i0); { I48 v = c0 ? mkI48() : I48(); sink(&v); } use(i0); C20 res; return res; }
