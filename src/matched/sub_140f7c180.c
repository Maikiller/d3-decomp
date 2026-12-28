// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void use2(int,int);
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct I8{int a[2]; I8(); I8(int); I8(const I8&); ~I8(); int x(); void v(); const char* p();}; void gI8(const I8&); void gvI8(I8); I8 mkI8();
void sub_140f7c180(int a0,int a1,int a2,const L24& z){ int i0=cond(); sink(&i0); use2(cond() ? I8().x() : 0, cond() ? I8().x() : 0); }
