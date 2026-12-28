typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { float f[4]; } V4;
void sub_1403a56c0(int* d, int* s) { d[0]=s[15]; d[1]=s[16]; d[2]=s[17]; d[3]=s[18]; d[4]=s[19]; *(V4*)(d+5)=*(V4*)(s+26); *(V4*)(d+9)=*(V4*)(s+30); *(V4*)(d+13)=*(V4*)(s+34); }
