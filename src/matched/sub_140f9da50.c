// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x10, object via lea [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
L72 sub_140f9da50(bool c0,bool c1,bool c2,bool c3,int a0,int a1,const C2& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[16]; sink(pad); L72 res; gC2(c0 ? mkC2() : C2()); gC2(c1 ? mkC2() : C2()); gC2(c2 ? mkC2() : C2()); gC2(c3 ? mkC2() : C2()); use(i0); return res; }
