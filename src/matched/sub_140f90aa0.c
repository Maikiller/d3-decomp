// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
int sub_140f90aa0(int a0,int a1,int a2,const C28& z){ { int q = cond() ? C28().x() : 0; sink(&q); } gL16(cond() ? mkL16() : L16()); return cond(); }
