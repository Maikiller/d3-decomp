// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x4, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
void sub_140f7b750(int a0,int a1,int a2,const C28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I72 o0; sink(&o0); gC1(cond() ? mkC1() : C1()); usep(cond() ? &(const C28&)C28() : 0); }
