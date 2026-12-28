// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x1, object via lea [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z7(int,int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
int sub_140f9ad90(const C2& z){ int i0=cond(); sink(&i0); z7(1,1,1,1,1,1,1); gC2(cond() ? mkC2() : C2()); C1 y; sink(&y); return cond(); }
