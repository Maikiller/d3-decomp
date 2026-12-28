typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct R { u64 a,b,c,d,e,f;
#pragma code_seg(".aux")
 R(u64 A,u64 B,u64 C,u64 D):a(A),b(B),c(C),d(D),e(0),f(0){} };
#pragma code_seg()
struct S { char p[0x60]; u64 x60, x68, p70, x78, x80, x88, x90, x98, xa0, xa8; R sub_1409f4f50(); };
R S::sub_1409f4f50(){ return R(x88+xa8, xa0-xa8, x60+x78, x68-x78); }
