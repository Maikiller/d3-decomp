// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x20, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
void z6(int,int,int,int,int,int);
struct C72{char a[72]; C72(); C72(int); C72(const C72&); ~C72(); int x(); void v(); const char* p();}; void gC72(const C72&); void gvC72(C72); C72 mkC72();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
struct I80{int a[20]; I80(); I80(int); I80(const I80&); ~I80(); int x(); void v(); const char* p();}; void gI80(const I80&); void gvI80(I80); I80 mkI80();
C72 sub_140f83bc0(bool c0,bool c1,bool c2,bool c3,bool c4,bool c5,bool c6,const L72& z){ char pad[48]; sink(pad); C72 res; z6(1,1,1,1,1,1); gI80(c0 ? mkI80() : I80()); gI80(c1 ? I80(1) : I80(2)); { int q = c2 ? L72().x() : 0; sink(&q); } { I80 v = c3 ? mkI80() : I80(); sink(&v); } c4 ? L72().v() : (void)0; gL72(c5 ? mkL72() : L72()); { I80 v = c6 ? mkI80() : I80(); sink(&v); } return res; }
