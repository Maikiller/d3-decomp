// EH unwind funclet: conditional destructor, flag [rbp+0x3c] bit 0x1, object via mov [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct K_p1_5604{int m; C2 sub_140f9c890(const C2& z);}; C2 K_p1_5604::sub_140f9c890(const C2& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z5(1,1,1,1,1); C2 res; if (cond()) use(C2().x()); else use();  return res; }
