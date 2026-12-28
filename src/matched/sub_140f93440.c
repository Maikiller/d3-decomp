// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x2, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
int sub_140f93440(bool c0,bool c1,int a0,const C2& z){ int i0=cond(); sink(&i0); { C2 v = c0 ? mkC2() : C2(); sink(&v); } { C2 v = c1 ? mkC2() : C2(); sink(&v); } return cond(); }
