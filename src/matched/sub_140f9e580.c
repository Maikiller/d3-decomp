// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x4, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
void sub_140f9e580(int a0,const L16& z){ int i0=cond(); sink(&i0); I12 o0; sink(&o0); gvL16(cond() ? L16() : z); usep(cond() ? L16().p() : ""); { C1 v = cond() ? mkC1() : C1(); sink(&v); } }
