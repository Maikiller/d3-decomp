// EH unwind funclet (conditional destructor, flag [rbp+0x30], pointer [rbp+0x68])
// flags: /O2 /TP /GS- /EHa ; matched = dtor$N (.text$x) inside the parent sub_140f5c5f0, not the parent
struct T8{char b[8]; T8(); ~T8();}; struct T24{char b[24]; T24(); ~T24();}; struct R{char b[8]; R(); ~R();};
int use(const void*); void vuse(const void*); void g(); void s4(int*); void sc(char*); void sink(const void*); int lv(int); void uv(int,int,int,int,int,int);
T8 mk8(); T24 mk24(); struct Q{ void m(const T8&); int n(const T8&); void m2(const T24&); int n2(const T24&);};
void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int);
struct M_140f5c5f0{ R sub_140f5c5f0(int c); }; R M_140f5c5f0::sub_140f5c5f0(int c){ int v0=lv(0);int v1=lv(1);int v2=lv(2);int v3=lv(3);R r; g(); uv(v0,v1,v2,v3,0,0);return r; }
