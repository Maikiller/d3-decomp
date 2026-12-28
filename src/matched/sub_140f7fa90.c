// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct I64{int a[16]; I64(); I64(int); I64(const I64&); ~I64(); int x(); void v(); const char* p();}; void gI64(const I64&); void gvI64(I64); I64 mkI64();
int sub_140f7fa90(bool c0,int a0,const I64& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z6(1,1,1,1,1,1); if (c0 && C1().x()) use(1); return cond(); }
