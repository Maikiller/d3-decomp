typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct O{void (**vt)(struct O*,int);}O;
void sub_1406c1550(void*u,O*p){ if(p) p->vt[0](p,5); }
