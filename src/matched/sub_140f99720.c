// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct I32{int a[8]; I32(); I32(int); I32(const I32&); ~I32(); int x(); void v(); const char* p();}; void gI32(const I32&); void gvI32(I32); I32 mkI32();
void sub_140f99720(bool c0,const L24& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); C2 o0; sink(&o0); z5(1,1,1,1,1); c0 && I32().x(); L24 y; sink(&y); }
