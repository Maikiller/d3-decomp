// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x2, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void z8(int,int,int,int,int,int,int,int);
struct L32{long long a[4]; L32(); L32(int); L32(const L32&); ~L32(); int x(); void v(); const char* p();}; void gL32(const L32&); void gvL32(L32); L32 mkL32();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
I28 sub_140f9adc0(bool c0,bool c1,bool c2,bool c3,int a0,int a1,int a2,const L32& z){ int i0=cond(); sink(&i0); z8(1,1,1,1,1,1,1,1); usep(c0 ? &(const L72&)L72() : 0); if (c1 || L32().x()) use(); usep(c2 ? L72().p() : ""); I28 res; c3 && L72().x(); return res; }
