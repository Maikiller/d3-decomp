// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x2, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
int cond();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
L24 sub_140f90650(int a0,const L24& z){ use(cond() ? L24().x() : 0); L24 res; use(); return res; }
