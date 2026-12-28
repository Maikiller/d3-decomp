// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct C64{char a[64]; C64(); C64(int); C64(const C64&); ~C64(); int x(); void v(); const char* p();}; void gC64(const C64&); void gvC64(C64); C64 mkC64();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
I80 sub_140f92830(bool c0,bool c1,bool c2,bool c3,bool c4,bool c5,bool c6,int a0,int a1,const C64& z){ c0 && C64().x(); c1 && C64().x(); c2 && C64().x(); c3 && C64().x(); c4 && C64().x(); c5 && C64().x(); I80 res; c6 && C64().x(); C12 y; sink(&y); return res; }
