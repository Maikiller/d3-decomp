// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
C40 sub_140f91a80(const C1& z){ C40 res; int i0=cond(); sink(&i0); { C1 v = cond() ? mkC1() : C1(); sink(&v); } { C1 v = cond() ? mkC1() : C1(); sink(&v); } use(i0); return res; }
