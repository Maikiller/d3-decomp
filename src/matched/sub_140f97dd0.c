// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x2, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
struct I32{int a[8]; I32(); I32(int); I32(const I32&); ~I32(); int x(); void v(); const char* p();}; void gI32(const I32&); void gvI32(I32); I32 mkI32();
struct K_p5_10271{int m; static I32 sub_140f97dd0(bool c0,bool c1,bool c2,bool c3,bool c4,bool c5,bool c6,const I32& z);}; I32 K_p5_10271::sub_140f97dd0(bool c0,bool c1,bool c2,bool c3,bool c4,bool c5,bool c6,const I32& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); L72 o0; sink(&o0); z5(1,1,1,1,1); if (c0) return I32(); if (c1) return I32(); if (c2) return I32(); if (c3) return I32(); if (c4) return I32(); if (c5) return I32(); use(c6 ? I32().x() : 0); I32 res;  return res; }
