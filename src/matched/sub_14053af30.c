/* 0x14053af30 */
/* zz[]: dead array on purpose, reproduces the unused "sub rsp,0x18" of the original */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{char p[0x18];int*a;int n;}O;
int sub_14053af30(O*o){ u32 zz[4]={-1}; if(o->n>3) return o->a[3]!=zz[0]; return 0; }
