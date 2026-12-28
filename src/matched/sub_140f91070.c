// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct L80{long long a[10]; L80(); L80(int); L80(const L80&); ~L80(); int x(); void v(); const char* p();}; void gL80(const L80&); void gvL80(L80); L80 mkL80();
struct I32{int a[8]; I32(); I32(int); I32(const I32&); ~I32(); int x(); void v(); const char* p();}; void gI32(const I32&); void gvI32(I32); I32 mkI32();
void sub_140f91070(int a0,int a1,int a2,const I32& z){ int i0=cond(); sink(&i0); char pad[64]; sink(pad); use2(cond() ? C12().x() : 0, cond() ? C12().x() : 0); { C12 v = cond() ? mkC12() : C12(); sink(&v); } use(cond() ? I32().x() : 0); gI32(cond() ? I32() : z); L80 y; sink(&y); }
