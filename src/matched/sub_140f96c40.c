// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x10, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C32{char a[32]; C32(); C32(int); C32(const C32&); ~C32(); int x(); void v(); const char* p();}; void gC32(const C32&); void gvC32(C32); C32 mkC32();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
I40 sub_140f96c40(const C32& z){ I24 o0; sink(&o0); if (cond() || C32().x()) use(); if (cond() || C32().x()) use(); if (cond() || C32().x()) use(); I40 res; if (cond() || C32().x()) use(); return res; }
