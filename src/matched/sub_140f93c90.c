// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x4, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z7(int,int,int,int,int,int,int);
struct L80{long long a[10]; L80(); L80(int); L80(const L80&); ~L80(); int x(); void v(); const char* p();}; void gL80(const L80&); void gvL80(L80); L80 mkL80();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
I28 sub_140f93c90(int a0,int a1,const L80& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[24]; sink(pad); z7(1,1,1,1,1,1,1); I28 res; cond() ? L80().v() : (void)0; cond() ? L80().v() : (void)0; return res; }
