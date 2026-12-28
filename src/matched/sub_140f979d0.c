// EH unwind funclet: conditional destructor, flag [rbp+0x28] bit 0x2, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
void sub_140f979d0(int a0,int a1,int a2,const C80& z){ int i0=cond(); sink(&i0); C2 o0; sink(&o0); C1 o1; sink(&o1); usep(cond() ? C80().p() : ""); usep(cond() ? C80().p() : ""); }
