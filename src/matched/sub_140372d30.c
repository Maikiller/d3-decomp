typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
struct X { int **d; u64 a; int n; int at(int i){ if(n<=i) return -1; return *d[i+1]; } }; struct O { char p[0x50]; X *x; };
extern "C" int sub_140372d30(O *o){ return o->x->at(1); }
