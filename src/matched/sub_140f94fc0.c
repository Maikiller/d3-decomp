// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void use2(int,int);
struct L32{long long a[4]; L32(); L32(int); L32(const L32&); ~L32(); int x(); void v(); const char* p();}; void gL32(const L32&); void gvL32(L32); L32 mkL32();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
I56 sub_140f94fc0(int a0,int a1,const L32& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I56 res; use2(cond() ? L32().x() : 0, cond() ? L32().x() : 0); return res; }
