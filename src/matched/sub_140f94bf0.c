// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x8, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
void z8(int,int,int,int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct L64{long long a[8]; L64(); L64(int); L64(const L64&); ~L64(); int x(); void v(); const char* p();}; void gL64(const L64&); void gvL64(L64); L64 mkL64();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
L64 sub_140f94bf0(bool c0,bool c1,bool c2,const I20& z){ z8(1,1,1,1,1,1,1,1); { C2 v = c0 ? mkC2() : C2(); sink(&v); } gvI20(c1 ? I20() : z); c2 && I20().x(); L64 res; return res; }
