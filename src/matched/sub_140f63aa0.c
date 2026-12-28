// EH unwind funclet (conditional destructor, flag [rbp+0x20], pointer [rbp+0x60])
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$N (.text$x) inside the parent sub_140f63aa0, not the parent
struct R{char b[8]; R(); ~R();};
int use(const void*); void g(); void s4(int*); void sc(char*);
void a0(); void a5(int,int,int,int,int); void a7(int,int,int,int,int,int,int); void a9(int,int,int,int,int,int,int,int,int); void a11(int,int,int,int,int,int,int,int,int,int,int);
struct T8{char b[8]; T8(); ~T8();};
struct T24{char b[24]; T24(); ~T24();};
R sub_140f63aa0(int c){ char buf[24]; sc(buf);char bu2[16]; sc(bu2); R r; g(); return r; }
