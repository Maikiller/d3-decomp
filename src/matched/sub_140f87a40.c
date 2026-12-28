// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via mov [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
struct K_p1_6644{int m; I8 sub_140f87a40(const I8& z);}; I8 K_p1_6644::sub_140f87a40(const I8& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z6(1,1,1,1,1,1); I8 res; gI8(cond() ? mkI8() : I8());  return res; }
