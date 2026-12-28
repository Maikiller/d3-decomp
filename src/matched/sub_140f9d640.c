// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x2, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
void sub_140f9d640(int a0,int a1,const C1& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); gC1(cond() ? C1() : z); gC1(cond() ? C1() : z); gC1(cond() ? C1() : z); use(i0); }
