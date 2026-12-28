// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x4, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
void usep(const void*);
void z8(int,int,int,int,int,int,int,int);
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct I20{int a[5]; I20(); I20(int); I20(const I20&); ~I20(); int x(); void v(); const char* p();}; void gI20(const I20&); void gvI20(I20); I20 mkI20();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
I20 sub_140f9adf0(bool c0,bool c1,const I72& z){ I20 res; z8(1,1,1,1,1,1,1,1); { int q = c0 ? I56().x() : 0; sink(&q); } usep(c1 ? I72().p() : ""); C12 y; sink(&y); return res; }
