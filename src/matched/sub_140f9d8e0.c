// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
void sub_140f9d8e0(bool c0,int a0,int a1,int a2,const L72& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); if (c0 && L72().x()) use(1); C24 y; sink(&y); }
