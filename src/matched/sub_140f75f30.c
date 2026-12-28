// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via mov [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
C24 sub_140f75f30(bool c0,int a0,int a1,int a2,const I12& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); C24 res; int i2=cond(); sink(&i2); usep(c0 ? &(const I12&)I12() : 0); return res; }
