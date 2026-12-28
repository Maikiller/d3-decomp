// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via mov [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
int cond();
void usep(const void*);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
C20 sub_140f9afe0(int a0,int a1,const I4& z){ usep(cond() ? &(const I4&)I4() : 0); C20 res; usep(cond() ? &(const I4&)I4() : 0); return res; }
