struct M{ char d[8]; int v; };
extern "C" { void *sub_1401c4cc0(void); void sub_1404a33f0(int,M*,int,void*); }
extern "C" void sub_14053bf30(void){ M m; m.v=1; sub_1404a33f0(0x19b,&m,0xc,sub_1401c4cc0()); }
