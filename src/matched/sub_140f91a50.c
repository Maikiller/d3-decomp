// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via mov [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
int cond();
struct C80{char a[80]; C80(); C80(int); C80(const C80&); ~C80(); int x(); void v(); const char* p();}; void gC80(const C80&); void gvC80(C80); C80 mkC80();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
struct K_p1_8889{int m; C80 sub_140f91a50(int a0,int a1,int a2,int a3,const I8& z);}; C80 K_p1_8889::sub_140f91a50(int a0,int a1,int a2,int a3,const I8& z){ C80 res; if (cond()) use(I8().x()); else use(); use(a0);use(a1);use(a2);use(a3); return res; }
