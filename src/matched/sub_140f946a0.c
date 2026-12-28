// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct L32{long long a[4]; L32(); L32(int); L32(const L32&); ~L32(); int x(); void v(); const char* p();}; void gL32(const L32&); void gvL32(L32); L32 mkL32();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
C12 sub_140f946a0(int a0,const L32& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[48]; sink(pad); gL32(cond() ? mkL32() : L32()); gL32(cond() ? L32() : z); gL32(cond() ? mkL32() : L32()); gI8(cond() ? I8(1) : I8(2)); C12 res; return res; }
