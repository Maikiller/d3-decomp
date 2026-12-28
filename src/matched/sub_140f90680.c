// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
C16 sub_140f90680(const L8& z){ int i0=cond(); sink(&i0); if (cond() || L8().x()) use(); if (cond() || L8().x()) use(); C16 res; if (cond() || L8().x()) use(); if (cond() || L8().x()) use(); return res; }
