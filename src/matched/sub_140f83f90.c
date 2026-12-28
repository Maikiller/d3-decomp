// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via mov [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct K_p1_9354{int m; L8 sub_140f83f90(const L8& z);}; L8 K_p1_9354::sub_140f83f90(const L8& z){ int i0=cond(); sink(&i0); z5(1,1,1,1,1); L8 res; use(cond() ? L8().x() : 0);  return res; }
