// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x2, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
L72 sub_140f97a30(int a0,const C1& z){ char pad[8]; sink(pad); z6(1,1,1,1,1,1); { int q = cond() ? C1().x() : 0; sink(&q); } L72 res; use(); return res; }
