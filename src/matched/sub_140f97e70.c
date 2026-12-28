// EH unwind funclet: conditional destructor, flag [rbp+0x28] bit 0x1, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
struct I32{int a[8]; I32(); I32(int); I32(const I32&); ~I32(); int x(); void v(); const char* p();}; void gI32(const I32&); void gvI32(I32); I32 mkI32();
I32 sub_140f97e70(int a0,const C48& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); usep(cond() ? C1().p() : ""); I32 res; return res; }
