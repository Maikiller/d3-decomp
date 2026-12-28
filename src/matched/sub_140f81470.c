// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
C20 sub_140f81470(const L24& z){ C20 res; int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); if (cond()) use(L24().x()); else use(); return res; }
