// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via lea [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
void z6(int,int,int,int,int,int);
struct L64{long long a[8]; L64(); L64(int); L64(const L64&); ~L64(); int x(); void v(); const char* p();}; void gL64(const L64&); void gvL64(L64); L64 mkL64();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
L64 sub_140f7dfd0(bool c0,bool c1,const I80& z){ I48 o0; sink(&o0); z6(1,1,1,1,1,1); if (c0 || I80().x()) use(); if (c1 || I80().x()) use(); L64 res; use(); return res; }
