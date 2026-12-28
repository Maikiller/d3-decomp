// EH unwind funclet (conditional destructor, flag [rbp+0x40], object [rbp+0x70])
// flags: /O2 /TP /GS- /EHa ; matched = dtor$N (.text$x) inside the parent sub_140f67d20, not the parent
struct T8{char b[8]; T8(); ~T8();}; struct T24{char b[24]; T24(); ~T24();}; struct R{char b[8]; R(); ~R();};
int use(const void*); void vuse(const void*); void g(); void s4(int*); void sc(char*); void sink(const void*); int lv(int); void uv(int,int,int,int,int,int);
T8 mk8(); T24 mk24(); struct Q{ void m(const T8&); int n(const T8&); void m2(const T24&); int n2(const T24&);};
void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int);
void sub_140f67d20(int c,int d,Q* q){ a7(1,2,3,4,5,6,7);const T8& r0 = (c&1) ? T8() : mk8(); sink(&r0);const T8& r1 = (c&2) ? T8() : mk8(); sink(&r1);const T8& r2 = (c&4) ? T8() : mk8(); sink(&r2);const T8& r3 = (c&8) ? T8() : mk8(); sink(&r3);const T8& r4 = (c&16) ? T8() : mk8(); sink(&r4);const T8& r5 = (c&32) ? T8() : mk8(); sink(&r5); }
