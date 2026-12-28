// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via lea [rbp+0x28]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct L64{long long a[8]; L64(); L64(int); L64(const L64&); ~L64(); int x(); void v(); const char* p();}; void gL64(const L64&); void gvL64(L64); L64 mkL64();
L64 sub_140f97a60(bool c0,const L64& z){ int i0=cond(); sink(&i0); L64 res; int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[80]; sink(pad); gL64(c0 ? L64(1) : L64(2)); return res; }
