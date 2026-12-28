// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct C64{char a[64]; C64(); C64(int); C64(const C64&); ~C64(); int x(); void v(); const char* p();}; void gC64(const C64&); void gvC64(C64); C64 mkC64();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
int sub_140f9d610(int a0,int a1,int a2,const C8& z){ char pad[64]; sink(pad); I56 o0; sink(&o0); C64 o1; sink(&o1); gC8(cond() ? C8(1) : C8(2)); C1 y; sink(&y); return cond(); }
