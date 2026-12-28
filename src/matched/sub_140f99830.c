// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void z5(int,int,int,int,int);
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
struct I64{int a[16]; I64(); I64(int); I64(const I64&); ~I64(); int x(); void v(); const char* p();}; void gI64(const I64&); void gvI64(I64); I64 mkI64();
int sub_140f99830(int a0,int a1,int a2,const I64& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); C80 o0; sink(&o0); L72 o1; sink(&o1); z5(1,1,1,1,1); if (cond() || I28().x()) use(); { int q = cond() ? I64().x() : 0; sink(&q); } { int q = cond() ? I64().x() : 0; sink(&q); } usep(cond() ? I28().p() : ""); return cond(); }
