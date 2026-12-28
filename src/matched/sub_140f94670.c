// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x10, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct C32{char a[32]; C32(); C32(int); C32(const C32&); ~C32(); int x(); void v(); const char* p();}; void gC32(const C32&); void gvC32(C32); C32 mkC32();
struct C64{char a[64]; C64(); C64(int); C64(const C64&); ~C64(); int x(); void v(); const char* p();}; void gC64(const C64&); void gvC64(C64); C64 mkC64();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
C32 sub_140f94670(int a0,int a1,int a2,const L48& z){ C32 res; char pad[80]; sink(pad); gvL48(cond() ? L48() : z); gL48(cond() ? L48() : z); { C28 v = cond() ? mkC28() : C28(); sink(&v); } use2(cond() ? L48().x() : 0, cond() ? L48().x() : 0); C64 y; sink(&y); use(); return res; }
