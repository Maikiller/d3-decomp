// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x2, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct L64{long long a[8]; L64(); L64(int); L64(const L64&); ~L64(); int x(); void v(); const char* p();}; void gL64(const L64&); void gvL64(L64); L64 mkL64();
void sub_140f7dea0(int a0,int a1,int a2,const L64& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z5(1,1,1,1,1); { int q = cond() ? L64().x() : 0; sink(&q); } { int q = cond() ? L64().x() : 0; sink(&q); } { int q = cond() ? L64().x() : 0; sink(&q); } }
