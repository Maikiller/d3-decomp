// funclet de unwind EH (destrutor condicional, flag [rbp+0x20], ponteiro [rbp+0x78])
// flags: /O2 /TP /GS- /EHa ; casada = dtor$N (.text$x) dentro do pai sub_140f69000, nao o pai
struct T8{char b[8]; T8(); ~T8();}; struct T24{char b[24]; T24(); ~T24();}; struct R{char b[8]; R(); ~R();};
int use(const void*); void vuse(const void*); void g(); void s4(int*); void sc(char*); void sink(const void*); int lv(int); void uv(int,int,int,int,int,int);
T8 mk8(); T24 mk24(); struct Q{ void m(const T8&); int n(const T8&); void m2(const T24&); int n2(const T24&);};
void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int);
struct M_140f69000{ R sub_140f69000(int c); }; R M_140f69000::sub_140f69000(int c){ int i0; s4(&i0);char buf[32]; sc(buf);(c&1) && use(&(const T8&)T8());(c&2) && use(&(const T8&)T8());(c&4) && use(&(const T8&)T8());R r; g(); return r; }
