// EH unwind funclet: conditional destructor, flag [rbp+0x2c] bit 0x2, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
struct K_p1_6106{int m; I56 sub_140f87860(int a0,const I40& z);}; I56 K_p1_6106::sub_140f87860(int a0,const I40& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); if (cond()) return mkI56(); use(cond() ? I40().x() : 0); use(a0); return I56(); }
