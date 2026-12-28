// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x40, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void use2(int,int);
void z8(int,int,int,int,int,int,int,int);
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
I40 sub_140f9aed0(const L16& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I40 res; int i2=cond(); sink(&i2); z8(1,1,1,1,1,1,1,1); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); use2(cond() ? L16().x() : 0, cond() ? L16().x() : 0); return res; }
