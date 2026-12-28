// EH unwind funclet (conditional destructor, flag [rbp+0x20], object [rbp+0x78])
// flags: /O2 /TP /GS- /EHa ; matched = dtor$N (.text$x) inside the parent sub_140f561f0, not the parent
struct R{char b[8]; R(); ~R();};
int use(const void*); void g(); void s4(int*); void sc(char*);
void a0(); void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int); void a11(int,int,int,int,int,int,int,int,int,int,int);
struct T8{char b[8]; T8(); ~T8();};
struct T24{char b[24]; T24(); ~T24();};
int sub_140f561f0(int c){ int i0; s4(&i0);int i1; s4(&i1);int i2; s4(&i2);char bu2[16]; sc(bu2); return c && use(&(const T8&)T8()); }
