// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via mov [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
I48 sub_140f88690(int a0,int a1,int a2,const C1& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z5(1,1,1,1,1); I48 res; { C1 v = cond() ? mkC1() : C1(); sink(&v); } { C1 v = cond() ? mkC1() : C1(); sink(&v); } { C1 v = cond() ? mkC1() : C1(); sink(&v); } return res; }
