// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x10, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct L32{long long a[4]; L32(); L32(int); L32(const L32&); ~L32(); int x(); void v(); const char* p();}; void gL32(const L32&); void gvL32(L32); L32 mkL32();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
I16 sub_140f91040(int a0,int a1,int a2,const I48& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I16 res; char pad[8]; sink(pad); C20 o0; sink(&o0); gL32(cond() ? mkL32() : L32()); gL32(cond() ? L32(1) : L32(2)); return res; }
