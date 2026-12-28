// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x8, object via lea [rbp+0x68]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void z6(int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C32{char a[32]; C32(); C32(int); C32(const C32&); ~C32(); int x(); void v(); const char* p();}; void gC32(const C32&); void gvC32(C32); C32 mkC32();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
struct I64{int a[16]; I64(); I64(int); I64(const I64&); ~I64(); int x(); void v(); const char* p();}; void gI64(const I64&); void gvI64(I64); I64 mkI64();
C1 sub_140f92bd0(bool c0,bool c1,bool c2,int a0,const L48& z){ C1 res; int i0=cond(); sink(&i0); char pad[48]; sink(pad); C32 o0; sink(&o0); I16 o1; sink(&o1); z6(1,1,1,1,1,1); if (c0 && I64().x()) use(1); usep(c1 ? &(const L48&)L48() : 0); { int q = c2 ? L48().x() : 0; sink(&q); } I56 y; sink(&y); return res; }
