// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
I80 sub_140f97280(int a0,int a1,int a2,const L16& z){ I80 res; int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); C28 o0; sink(&o0); if (cond() && L16().x()) use(1); gL16(cond() ? L16() : z); use(cond() ? C20().x() : 0); gvL16(cond() ? L16() : z); gC20(cond() ? mkC20() : C20()); usep(cond() ? C20().p() : ""); usep(cond() ? &(const L16&)L16() : 0); return res; }
