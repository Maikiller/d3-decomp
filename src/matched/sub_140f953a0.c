// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x10, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
I12 sub_140f953a0(int a0,const C20& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z6(1,1,1,1,1,1); gvC20(cond() ? C20() : z); I12 res; gvC20(cond() ? C20() : z); gvC20(cond() ? C20() : z); gvC20(cond() ? C20() : z); gvC20(cond() ? C20() : z); gvC20(cond() ? C20() : z); gvC20(cond() ? C20() : z); I4 y; sink(&y); use(i0); return res; }
