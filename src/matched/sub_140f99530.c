// EH unwind funclet: conditional destructor, flag [rbp+0x2c] bit 0x1, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
void sub_140f99530(int a0,int a1,int a2,const I20& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); if (cond() || I20().x()) use(); }
