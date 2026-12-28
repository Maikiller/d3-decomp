// funclet de unwind EH: destrutor condicional, flag [rbp+0x30] bit 0x2, objeto via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$1 (.text$x) do pai sintetico abaixo
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
I72 sub_140f99860(bool c0,int a0,int a1,const I40& z){ int i0=cond(); sink(&i0); z6(1,1,1,1,1,1); { I40 v = c0 ? mkI40() : I40(); sink(&v); } I72 res; return res; }
