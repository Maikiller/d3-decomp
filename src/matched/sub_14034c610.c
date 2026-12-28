struct M{ char d[8]; int v; };
extern "C" { void *sub_1401c4cc0(void); void sub_1404a33f0(int,M*,int,void*); }
extern "C" void sub_14034c610(void){ M m; m.v=0; sub_1404a33f0(0x181,&m,0xc,sub_1401c4cc0()); }
