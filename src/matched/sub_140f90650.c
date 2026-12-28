// funclet de unwind EH: destrutor condicional, flag [rbp+0x20] bit 0x2, objeto via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$1 (.text$x) do pai sintetico abaixo
void use(int);
void use();
int cond();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
L24 sub_140f90650(int a0,const L24& z){ use(cond() ? L24().x() : 0); L24 res; use(); return res; }
