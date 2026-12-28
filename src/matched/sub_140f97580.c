// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
C16 sub_140f97580(bool c0,const C28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); I28 o0; sink(&o0); C16 res; gvC28(c0 ? C28() : z); return res; }
