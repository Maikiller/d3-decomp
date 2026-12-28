// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct I12{int a[3]; I12(); I12(int); I12(const I12&); ~I12(); int x(); void v(); const char* p();}; void gI12(const I12&); void gvI12(I12); I12 mkI12();
struct I64{int a[16]; I64(); I64(int); I64(const I64&); ~I64(); int x(); void v(); const char* p();}; void gI64(const I64&); void gvI64(I64); I64 mkI64();
I64 sub_140f9edd0(bool c0,bool c1,bool c2,const I12& z){ gC8(c0 ? mkC8() : C8()); if (c1) use(C8().x()); else use(); { int q = c2 ? C8().x() : 0; sink(&q); } I64 res; return res; }
