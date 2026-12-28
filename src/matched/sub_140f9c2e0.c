// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via mov [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
L48 sub_140f9c2e0(int a0,const I16& z){ int i0=cond(); sink(&i0); L48 res; z5(1,1,1,1,1); gI16(cond() ? mkI16() : I16()); return res; }
