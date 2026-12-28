// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x10, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
void z5(int,int,int,int,int);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
C8 sub_140f83b90(int a0,const I4& z){ C8 res; int i0=cond(); sink(&i0); z5(1,1,1,1,1); if (cond() || I24().x()) use(); if (cond() || I24().x()) use(); use2(cond() ? I24().x() : 0, cond() ? I24().x() : 0); { int q = cond() ? I24().x() : 0; sink(&q); } return res; }
