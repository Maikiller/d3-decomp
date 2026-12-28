// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x8, object via mov [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
C2 sub_140f9cf00(const C2& z){ int i0=cond(); sink(&i0); cond() ? C2().v() : (void)0; cond() ? C2().v() : (void)0; cond() ? C2().v() : (void)0; C2 res; cond() ? C2().v() : (void)0; return res; }
