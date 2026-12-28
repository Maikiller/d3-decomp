// EH unwind funclet: conditional destructor, flag [rbp+0x60] bit 0x1, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void z7(int,int,int,int,int,int,int);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
void sub_140f7f4d0(bool c0,int a0,int a1,const C8& z){ z7(1,1,1,1,1,1,1); if (c0 || C8().x()) use(); }
