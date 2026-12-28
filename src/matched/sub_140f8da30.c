// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x1, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z8(int,int,int,int,int,int,int,int);
struct C56{char a[56]; C56(); C56(int); C56(const C56&); ~C56(); int x(); void v(); const char* p();}; void gC56(const C56&); void gvC56(C56); C56 mkC56();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
void sub_140f8da30(int a0,int a1,int a2,const I20& z){ C56 o0; sink(&o0); z8(1,1,1,1,1,1,1,1); gI20(cond() ? I20(1) : I20(2)); gI20(cond() ? I20(1) : I20(2)); }
