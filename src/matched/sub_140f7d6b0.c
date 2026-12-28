// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x2, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
void sub_140f7d6b0(int a0,int a1,int a2,const L8& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z5(1,1,1,1,1); { L8 v = cond() ? mkL8() : L8(); sink(&v); } }
