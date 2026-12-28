// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via lea [rbp+0x28]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
L48 sub_140f7a1a0(bool c0,bool c1,int a0,int a1,const I28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); gI28(c0 ? I28(1) : I28(2)); L48 res; gI28(c1 ? I28(1) : I28(2)); return res; }
