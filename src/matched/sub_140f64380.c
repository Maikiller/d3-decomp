// EH unwind funclet (conditional destructor, flag [rbp+0x40], object [rbp+0x48])
// flags: /O2 /TP /GS- /EHa ; matched = dtor$N (.text$x) inside the parent sub_140f64380, not the parent
struct T8{char b[8]; T8(); ~T8();}; struct T24{char b[24]; T24(); ~T24();}; struct R{char b[8]; R(); ~R();};
int use(const void*); void vuse(const void*); void g(); void s4(int*); void sc(char*); void sink(const void*); int lv(int); void uv(int,int,int,int,int,int);
T8 mk8(); T24 mk24(); struct Q{ void m(const T8&); int n(const T8&); void m2(const T24&); int n2(const T24&);};
void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int);
void sub_140f64380(int c,int d,Q* q){ int i0; s4(&i0);char buf[32]; sc(buf);a7(1,2,3,4,5,6,7);int rr0 = (c&1) && use(&(const T8&)T8()); sink(&rr0);int rr1 = (c&2) && use(&(const T8&)T8()); sink(&rr1); }
