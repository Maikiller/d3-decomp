// EH unwind funclet: conditional destructor, flag [rbp+0x2c] bit 0x1, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct C32{char a[32]; C32(); C32(int); C32(const C32&); ~C32(); int x(); void v(); const char* p();}; void gC32(const C32&); void gvC32(C32); C32 mkC32();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
int sub_140f75230(bool c0,int a0,int a1,const L8& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); usep(c0 ? C2().p() : ""); C32 y; sink(&y); return cond(); }
