// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x2, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct L40{long long a[5]; L40(); L40(int); L40(const L40&); ~L40(); int x(); void v(); const char* p();}; void gL40(const L40&); void gvL40(L40); L40 mkL40();
void sub_140f9e930(bool c0,int a0,int a1,int a2,const C1& z){ int i0=cond(); sink(&i0); gC1(c0 ? C1() : z); L40 y; sink(&y); }
