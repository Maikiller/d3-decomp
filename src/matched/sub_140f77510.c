// funclet de unwind EH: destrutor condicional, flag [rbp+0x20] bit 0x1, objeto via mov [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$0 (.text$x) do pai sintetico abaixo
void use(int);
void use();
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct K_p1_8899{int m; C24 sub_140f77510(bool c0,int a0,int a1,const C24& z);}; C24 K_p1_8899::sub_140f77510(bool c0,int a0,int a1,const C24& z){ C24 res; if (c0 && C24().x()) use(1); use(a0); return res; }
