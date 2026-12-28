// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x10, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$4 (.text$x) of the synthetic parent below
void sink(void*);
void z5(int,int,int,int,int);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
I72 sub_140f983d0(bool c0,bool c1,bool c2,bool c3,int a0,int a1,int a2,const C20& z){ char pad[8]; sink(pad); z5(1,1,1,1,1); I72 res; c0 && C20().x(); c1 && C20().x(); c2 && C20().x(); c3 && C20().x(); return res; }
