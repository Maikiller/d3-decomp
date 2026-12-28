// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via lea [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
void sub_140f9d730(bool c0,bool c1,int a0,const C80& z){ gC80(c0 ? C80(1) : C80(2)); { C1 v = c1 ? mkC1() : C1(); sink(&v); } }
