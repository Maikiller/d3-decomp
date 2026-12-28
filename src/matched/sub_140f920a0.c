// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x2, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
void z6(int,int,int,int,int,int);
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
C12 sub_140f920a0(const I12& z){ char pad[48]; sink(pad); z6(1,1,1,1,1,1); C12 res; use2(cond() ? I12().x() : 0, cond() ? I12().x() : 0); use(); return res; }
