// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
L72 sub_140f986e0(bool c0,bool c1,const C20& z){ L72 res; gvC20(c0 ? C20() : z); gvC20(c1 ? C20() : z); return res; }
