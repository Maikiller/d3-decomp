/* 0x1404f17a0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{char p[0x48];int*d;int n;}A; typedef struct{char p[0x18];A*a;}O;
int sub_1404f17a0(O*o,int i){ u64 zz[2]={0}; A*a=*(A**)((char*)o+0x18+zz[0]); if(a && i<a->n) return a->d[i]; return 0; }
