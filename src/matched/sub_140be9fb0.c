// sub_140be9fb0 (61 bytes) EXACT flags: /O2 /TP /GS- /EHa
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct A { ~A(); };
struct S { u64 a[7]; u32 b; A m; S(); }; S::S(){ volatile u64*q=a; q[3]=0;q[4]=0;q[5]=0;q[6]=0;*(volatile u64*)&b=0; q[0]=0;q[1]=0;q[2]=0;q[3]=0;q[4]=0;q[5]=0;q[6]=0; b=0; }
