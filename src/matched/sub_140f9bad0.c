// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x40, object via lea [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
I12 sub_140f9bad0(int a0,int a1,const I48& z){ int i0=cond(); sink(&i0); z5(1,1,1,1,1); I12 res; gI48(cond() ? I48(1) : I48(2)); gI48(cond() ? I48(1) : I48(2)); gI48(cond() ? I48(1) : I48(2)); gI48(cond() ? I48(1) : I48(2)); gI48(cond() ? I48(1) : I48(2)); gI48(cond() ? I48(1) : I48(2)); gI48(cond() ? I48(1) : I48(2)); return res; }
