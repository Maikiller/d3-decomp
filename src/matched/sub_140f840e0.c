// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x8, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void use(int);
void use();
void z8(int,int,int,int,int,int,int,int);
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct L32{long long a[4]; L32(); L32(int); L32(const L32&); ~L32(); int x(); void v(); const char* p();}; void gL32(const L32&); void gvL32(L32); L32 mkL32();
C12 sub_140f840e0(bool c0,bool c1,const L32& z){ z8(1,1,1,1,1,1,1,1); C12 res; gL8(c0 ? mkL8() : L8()); gL8(c1 ? L8(1) : L8(2)); use(); return res; }
