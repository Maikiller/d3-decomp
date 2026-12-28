// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x8, object via mov [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void use(int);
void use();
int cond();
void usep(const void*);
void z6(int,int,int,int,int,int);
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
struct K_p1_6981{int m; I48 sub_140f92ee0(int a0,int a1,const I4& z);}; I48 K_p1_6981::sub_140f92ee0(int a0,int a1,const I4& z){ z6(1,1,1,1,1,1); cond() ? I4().v() : (void)0; cond() ? I4().v() : (void)0; cond() ? I4().v() : (void)0; I48 res; { const I4& v = cond() ? mkI4() : z; usep(&v); } use(a0); return res; }
