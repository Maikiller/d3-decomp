// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
I80 sub_140f795c0(int a0,int a1,const L72& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); L8 o0; sink(&o0); z5(1,1,1,1,1); use(cond() ? L72().x() : 0); C16 y; sink(&y); I80 res; return res; }
