// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x2, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct L40{long long a[5]; L40(); L40(int); L40(const L40&); ~L40(); int x(); void v(); const char* p();}; void gL40(const L40&); void gvL40(L40); L40 mkL40();
int sub_140f9e550(int a0,int a1,const L40& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); C1 o0; sink(&o0); C8 o1; sink(&o1); gL40(cond() ? mkL40() : L40()); if (cond() || L40().x()) use(); cond() && C1().x(); return cond(); }
