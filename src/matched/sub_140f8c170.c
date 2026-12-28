// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via mov [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
int cond();
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
struct L80{long long a[10]; L80(); L80(int); L80(const L80&); ~L80(); int x(); void v(); const char* p();}; void gL80(const L80&); void gvL80(L80); L80 mkL80();
L80 sub_140f8c170(const C4& z){ L80 res; use(cond() ? C4().x() : 0); return res; }
