// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x10, object via lea [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z7(int,int,int,int,int,int,int);
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct L80{long long a[10]; L80(); L80(int); L80(const L80&); ~L80(); int x(); void v(); const char* p();}; void gL80(const L80&); void gvL80(L80); L80 mkL80();
struct I32{int a[8]; I32(); I32(int); I32(const I32&); ~I32(); int x(); void v(); const char* p();}; void gI32(const I32&); void gvI32(I32); I32 mkI32();
I32 sub_140f93d40(int a0,int a1,int a2,const L80& z){ int i0=cond(); sink(&i0); z7(1,1,1,1,1,1,1); gL80(cond() ? L80(1) : L80(2)); gL80(cond() ? L80(1) : L80(2)); gL80(cond() ? L80(1) : L80(2)); gL80(cond() ? L80(1) : L80(2)); I32 res; L8 y; sink(&y); return res; }
