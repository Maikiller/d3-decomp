// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
C4 sub_140f96d30(const C28& z){ int i0=cond(); sink(&i0); C4 res; int i1=cond(); sink(&i1); C8 o0; sink(&o0); I72 o1; sink(&o1); gC28(cond() ? mkC28() : C28()); if (cond() && L16().x()) use(1); if (cond() || L16().x()) use(); usep(cond() ? &(const L16&)L16() : 0); C28 y; sink(&y); use(i0); return res; }
