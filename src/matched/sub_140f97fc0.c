// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x20, object via lea [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
struct I32{int a[8]; I32(); I32(int); I32(const I32&); ~I32(); int x(); void v(); const char* p();}; void gI32(const I32&); void gvI32(I32); I32 mkI32();
void sub_140f97fc0(int a0,int a1,int a2,const I32& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[48]; sink(pad); z6(1,1,1,1,1,1); cond() && I32().x(); if (cond() || I8().x()) use(); gI32(cond() ? mkI32() : I32()); gI32(cond() ? I32() : z); use(i0); }
