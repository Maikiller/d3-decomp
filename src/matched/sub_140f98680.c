// EH unwind funclet: conditional destructor, flag [rbp+0x28] bit 0x1, object via mov [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct K_p1_6470{int m; C20 sub_140f98680(bool c0,int a0,int a1,int a2,int a3,const C20& z);}; C20 K_p1_6470::sub_140f98680(bool c0,int a0,int a1,int a2,int a3,const C20& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); if (c0) use(C20().x()); else use(); C20 res; use(a0);use(a1);use(a2);use(a3); return res; }
