// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x40, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$7 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct L64{long long a[8]; L64(); L64(int); L64(const L64&); ~L64(); int x(); void v(); const char* p();}; void gL64(const L64&); void gvL64(L64); L64 mkL64();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
L64 sub_140f975e0(bool c0,bool c1,bool c2,const I4& z){ int i0=cond(); sink(&i0); L64 res; C8 o0; sink(&o0); gI4(c0 ? I4(1) : I4(2)); gI4(c1 ? I4(1) : I4(2)); gI4(c2 ? I4(1) : I4(2)); return res; }
