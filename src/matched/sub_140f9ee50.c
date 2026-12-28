// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via lea [rbp+0x28]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
I40 sub_140f9ee50(int a0,int a1,const C40& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); usep(cond() ? &(const C40&)C40() : 0); I40 res; return res; }
