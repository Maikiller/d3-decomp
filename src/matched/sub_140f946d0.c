// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x40, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
L24 sub_140f946d0(const L48& z){ int i0=cond(); sink(&i0); char pad[24]; sink(pad); gL48(cond() ? L48(1) : L48(2)); gL48(cond() ? L48(1) : L48(2)); L24 res; gL48(cond() ? L48(1) : L48(2)); gL48(cond() ? L48(1) : L48(2)); C2 y; sink(&y); return res; }
