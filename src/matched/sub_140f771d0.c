// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x2, object via lea [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct L32{long long a[4]; L32(); L32(int); L32(const L32&); ~L32(); int x(); void v(); const char* p();}; void gL32(const L32&); void gvL32(L32); L32 mkL32();
C12 sub_140f771d0(const C40& z){ int i0=cond(); sink(&i0); char pad[64]; sink(pad); L24 o0; sink(&o0); L32 o1; sink(&o1); z5(1,1,1,1,1); { C40 v = cond() ? mkC40() : C40(); sink(&v); } use(cond() ? C40().x() : 0); gC40(cond() ? C40() : z); gC8(cond() ? mkC8() : C8()); C12 res; return res; }
