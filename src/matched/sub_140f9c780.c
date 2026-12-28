// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via mov [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
struct K_p1_9040{int m; C40 sub_140f9c780(int a0,int a1,int a2,int a3,const C20& z);}; C40 K_p1_9040::sub_140f9c780(int a0,int a1,int a2,int a3,const C20& z){ int i0=cond(); sink(&i0); z6(1,1,1,1,1,1); C40 res; if (cond() && C20().x()) use(1); use(cond() ? C20().x() : 0); if (cond() && C20().x()) use(1); if (cond()) use(C20().x()); else use(); use(a0);use(a3); return res; }
