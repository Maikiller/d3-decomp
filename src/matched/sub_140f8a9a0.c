// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x1, object via mov [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void z8(int,int,int,int,int,int,int,int);
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct K_p1_4086{int m; L8 sub_140f8a9a0(bool c0,int a0,int a1,int a2,const L8& z);}; L8 K_p1_4086::sub_140f8a9a0(bool c0,int a0,int a1,int a2,const L8& z){ z8(1,1,1,1,1,1,1,1); L8 res; if (c0) use(L8().x()); else use(); use(a0);use(a1);use(a2); return res; }
