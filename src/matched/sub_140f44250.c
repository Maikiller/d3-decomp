typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 q0,q8,q10; int d18,d1c;} S;
void sub_140f44250(volatile S *p,u64 x,int n){ p->q0=0; p->d1c=0; p->q10=x; p->q8=x; p->d18=n; }
