// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x20, object via mov [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$7 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct L80{long long a[10]; L80(); L80(int); L80(const L80&); ~L80(); int x(); void v(); const char* p();}; void gL80(const L80&); void gvL80(L80); L80 mkL80();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
L80 sub_140f9c400(int a0,int a1,int a2,const C4& z){ char pad[8]; sink(pad); L8 o0; sink(&o0); I16 o1; sink(&o1); z5(1,1,1,1,1); { int q = cond() ? C4().x() : 0; sink(&q); } { int q = cond() ? C4().x() : 0; sink(&q); } { int q = cond() ? C4().x() : 0; sink(&q); } { int q = cond() ? C4().x() : 0; sink(&q); } { int q = cond() ? C4().x() : 0; sink(&q); } L80 res; { int q = cond() ? C4().x() : 0; sink(&q); } { int q = cond() ? C4().x() : 0; sink(&q); } return res; }
