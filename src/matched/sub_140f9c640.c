// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x10, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void use2(int,int);
void z6(int,int,int,int,int,int);
struct C64{char a[64]; C64(); C64(int); C64(const C64&); ~C64(); int x(); void v(); const char* p();}; void gC64(const C64&); void gvC64(C64); C64 mkC64();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
I20 sub_140f9c640(bool c0,bool c1,bool c2,bool c3,bool c4,bool c5,bool c6,const L24& z){ L8 o0; sink(&o0); z6(1,1,1,1,1,1); I20 res; { int q = c0 ? C64().x() : 0; sink(&q); } use2(c1 ? L24().x() : 0, cond() ? L24().x() : 0); { L24 v = c2 ? mkL24() : L24(); sink(&v); } usep(c3 ? &(const C64&)C64() : 0); gL24(c4 ? L24(1) : L24(2)); use2(c5 ? L24().x() : 0, cond() ? L24().x() : 0); if (c6 || C64().x()) use(); use(); return res; }
