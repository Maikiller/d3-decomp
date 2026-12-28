typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u16 a,b,c;} S;
void sub_140260350(S *p, u32 n){ u32 i; for(i=0;i<n;i++) p[i].a &= 0xe000; }
