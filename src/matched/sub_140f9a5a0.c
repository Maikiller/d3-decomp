// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x8, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
int cond();
void z5(int,int,int,int,int);
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
struct L40{long long a[5]; L40(); L40(int); L40(const L40&); ~L40(); int x(); void v(); const char* p();}; void gL40(const L40&); void gvL40(L40); L40 mkL40();
C48 sub_140f9a5a0(int a0,int a1,int a2,const L40& z){ z5(1,1,1,1,1); gvL40(cond() ? L40() : z); gvL40(cond() ? L40() : z); C48 res; return res; }
