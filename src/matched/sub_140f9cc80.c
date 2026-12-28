// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct C32{char a[32]; C32(); C32(int); C32(const C32&); ~C32(); int x(); void v(); const char* p();}; void gC32(const C32&); void gvC32(C32); C32 mkC32();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
C4 sub_140f9cc80(bool c0,bool c1,bool c2,bool c3,int a0,int a1,const C32& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); char pad[32]; sink(pad); C4 res; gvC32(c0 ? C32() : z); gC32(c1 ? C32(1) : C32(2)); c2 && C32().x(); if (c3) use(I48().x()); else use(); return res; }
