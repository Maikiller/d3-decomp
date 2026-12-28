// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
I24 sub_140f9e6b0(bool c0,bool c1,int a0,int a1,int a2,const I28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[24]; sink(pad); z6(1,1,1,1,1,1); c0 && I28().x(); { int q = c1 ? I4().x() : 0; sink(&q); } I24 res; return res; }
