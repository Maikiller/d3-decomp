// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x1, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z7(int,int,int,int,int,int,int);
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
void sub_140f7fe20(bool c0,int a0,int a1,const I80& z){ int i0=cond(); sink(&i0); z7(1,1,1,1,1,1,1); { int q = c0 ? C28().x() : 0; sink(&q); } }
