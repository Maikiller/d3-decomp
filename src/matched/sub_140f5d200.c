// funclet de unwind EH (destrutor condicional, flag [rbp+0x30], objeto [rbp+0x50])
// flags: /O2 /TP /GS- /EHa ; casada = dtor$N (.text$x) dentro do pai sub_140f5d200, nao o pai
struct T8{char b[8]; T8(); ~T8();}; struct T24{char b[24]; T24(); ~T24();}; struct R{char b[8]; R(); ~R();};
int use(const void*); void vuse(const void*); void g(); void s4(int*); void sc(char*); void sink(const void*); int lv(int); void uv(int,int,int,int,int,int);
T8 mk8(); T24 mk24(); struct Q{ void m(const T8&); int n(const T8&); void m2(const T24&); int n2(const T24&);};
void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int);
void sub_140f5d200(int c,int d,Q* q){ int i0; s4(&i0);int i1; s4(&i1);char buf[16]; sc(buf);a5(1,2,3,4,5);const T8& r0 = (c&1) ? T8() : mk8(); sink(&r0);const T8& r1 = (c&2) ? T8() : mk8(); sink(&r1); }
