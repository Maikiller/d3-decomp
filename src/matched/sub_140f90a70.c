// EH unwind funclet: conditional destructor, flag [rbp+0x44] bit 0x1, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z7(int,int,int,int,int,int,int);
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
void sub_140f90a70(bool c0,int a0,const I48& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[40]; sink(pad); z7(1,1,1,1,1,1,1); if (c0 && I48().x()) use(1); L16 y; sink(&y); }
