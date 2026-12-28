// funclet de unwind EH (destrutor condicional, flag [rbp+0x30], objeto [rbp+0x48])
// flags: /O2 /TP /GS- /EHa ; casada = dtor$N (.text$x) dentro do pai sub_140f6b9b0, nao o pai
struct R{char b[8]; R(); ~R();};
int use(const void*); void g(); void s4(int*); void sc(char*);
void a0(); void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int); void a11(int,int,int,int,int,int,int,int,int,int,int);
struct T8{char b[8]; T8(); ~T8();};
struct T24{char b[24]; T24(); ~T24();};
int sub_140f6b9b0(int c){ char buf[32]; sc(buf);char bu2[16]; sc(bu2);a5(1,2,3,4,5); return c && use(&(const T24&)T24()); }
