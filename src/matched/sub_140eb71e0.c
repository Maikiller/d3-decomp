typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 q[5]; int n;} S;
S *sub_140eb71e0(S *p,int n){ p->n=n; p->q[0]=0; p->q[1]=0; p->q[2]=0; p->q[3]=0; p->q[4]=0; return p; }
