// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x2, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
void sub_140f844a0(int a0,int a1,int a2,const C40& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); char pad[64]; sink(pad); C20 o0; sink(&o0); I40 o1; sink(&o1); z5(1,1,1,1,1); { int q = cond() ? C40().x() : 0; sink(&q); } { int q = cond() ? C40().x() : 0; sink(&q); } }
