// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
void sub_140f943f0(int a0,int a1,int a2,const I40& z){ int i0=cond(); sink(&i0); gI40(cond() ? I40() : z); gI40(cond() ? I40() : z); gI40(cond() ? I40() : z); }
