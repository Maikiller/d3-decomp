// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x10, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
C28 sub_140f94340(int a0,const C20& z){ int i0=cond(); sink(&i0); C40 o0; sink(&o0); gC20(cond() ? C20() : z); gvC20(cond() ? C20() : z); usep(cond() ? C20().p() : ""); C28 res; return res; }
