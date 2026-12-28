// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x4, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z8(int,int,int,int,int,int,int,int);
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
int sub_140f94bc0(int a0,int a1,int a2,const C80& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z8(1,1,1,1,1,1,1,1); if (cond()) use(I20().x()); else use(); { C80 v = cond() ? mkC80() : C80(); sink(&v); } if (cond() && C80().x()) use(1); if (cond()) use(C80().x()); else use(); return cond(); }
