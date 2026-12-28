// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x8, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
I16 sub_140f97bd0(bool c0,bool c1,bool c2,int a0,int a1,int a2,const I28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); usep(c0 ? &(const I28&)I28() : 0); usep(c1 ? &(const I28&)I28() : 0); I16 res; usep(c2 ? &(const I28&)I28() : 0); return res; }
