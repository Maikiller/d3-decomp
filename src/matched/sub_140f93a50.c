// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x1, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z7(int,int,int,int,int,int,int);
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
C80 sub_140f93a50(int a0,int a1,const I4& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z7(1,1,1,1,1,1,1); { I4 v = cond() ? mkI4() : I4(); sink(&v); } { I4 v = cond() ? mkI4() : I4(); sink(&v); } { I4 v = cond() ? mkI4() : I4(); sink(&v); } { I4 v = cond() ? mkI4() : I4(); sink(&v); } { I4 v = cond() ? mkI4() : I4(); sink(&v); } { I4 v = cond() ? mkI4() : I4(); sink(&v); } { I4 v = cond() ? mkI4() : I4(); sink(&v); } C80 res; return res; }
