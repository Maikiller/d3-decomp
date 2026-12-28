// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
void sub_140f7de70(int a0,const I28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z5(1,1,1,1,1); cond() ? I28().v() : (void)0; }
