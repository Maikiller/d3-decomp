// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x10, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void use2(int,int);
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct L64{long long a[8]; L64(); L64(int); L64(const L64&); ~L64(); int x(); void v(); const char* p();}; void gL64(const L64&); void gvL64(L64); L64 mkL64();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
I24 sub_140f97250(const C80& z){ I24 res; int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); { int q = cond() ? C80().x() : 0; sink(&q); } gvC80(cond() ? C80() : z); gC80(cond() ? C80() : z); gvC80(cond() ? C80() : z); gC80(cond() ? mkC80() : C80()); use2(cond() ? C80().x() : 0, cond() ? C80().x() : 0); cond() ? L64().v() : (void)0; return res; }
