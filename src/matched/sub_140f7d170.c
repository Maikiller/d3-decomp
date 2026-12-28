// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x2, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void use2(int,int);
void z6(int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
void sub_140f7d170(bool c0,int a0,int a1,const C1& z){ z6(1,1,1,1,1,1); use2(c0 ? C1().x() : 0, cond() ? C1().x() : 0); C8 y; sink(&y); }
