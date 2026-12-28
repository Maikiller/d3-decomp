// EH unwind funclet: conditional destructor, flag [rbp+0x70] bit 0x1, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
void sub_140f7f350(bool c0,int a0,int a1,const I16& z){ int i0=cond(); sink(&i0); char pad[8]; sink(pad); z6(1,1,1,1,1,1); gI16(c0 ? I16(1) : I16(2)); }
