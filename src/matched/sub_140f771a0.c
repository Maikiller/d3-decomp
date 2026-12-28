// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via lea [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
void z6(int,int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct I40{int a[10]; I40(); I40(int); I40(const I40&); ~I40(); int x(); void v(); const char* p();}; void gI40(const I40&); void gvI40(I40); I40 mkI40();
I40 sub_140f771a0(bool c0,const C2& z){ z6(1,1,1,1,1,1); if (c0 || C2().x()) use(); I40 y; sink(&y); I40 res; return res; }
