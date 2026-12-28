// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x8, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct C32{char a[32]; C32(); C32(int); C32(const C32&); ~C32(); int x(); void v(); const char* p();}; void gC32(const C32&); void gvC32(C32); C32 mkC32();
struct I64{int a[16]; I64(); I64(int); I64(const I64&); ~I64(); int x(); void v(); const char* p();}; void gI64(const I64&); void gvI64(I64); I64 mkI64();
C24 sub_140f9b590(const C32& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); C24 res; int i2=cond(); sink(&i2); gvC32(cond() ? C32() : z); { I64 v = cond() ? mkI64() : I64(); sink(&v); } usep(cond() ? I64().p() : ""); return res; }
