// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x2, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C4{char a[4]; C4(); C4(int); C4(const C4&); ~C4(); int x(); void v(); const char* p();}; void gC4(const C4&); void gvC4(C4); C4 mkC4();
int sub_140f99780(const C4& z){ int i0=cond(); sink(&i0); usep(cond() ? &(const C4&)C4() : 0); usep(cond() ? &(const C4&)C4() : 0); return cond(); }
