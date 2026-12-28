// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x1, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
I72 sub_140f9d700(bool c0,bool c1,bool c2,bool c3,const C2& z){ gC2(c0 ? C2(1) : C2(2)); gC2(c1 ? C2(1) : C2(2)); gC2(c2 ? C2(1) : C2(2)); I72 res; gC2(c3 ? C2(1) : C2(2)); return res; }
