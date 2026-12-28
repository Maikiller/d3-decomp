// funclet de unwind EH: destrutor condicional, flag [rbp+0x28] bit 0x1, objeto via lea [rbp+0x30]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$0 (.text$x) do pai sintetico abaixo
void sink(void*);
int cond();
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
int sub_140f979a0(bool c0,int a0,int a1,const L56& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); { int q = c0 ? L56().x() : 0; sink(&q); } return cond(); }
