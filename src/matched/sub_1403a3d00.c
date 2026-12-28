typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { float f[4]; } V4;
void sub_1403a3d00(char* p, int* s) { float k=*(float*)(p+0xb8); int* d=(int*)p; d[15]=s[0]; d[16]=s[1]; d[17]=s[2]; *(float*)(p+0x48)=k*((float*)s)[3]; *(float*)(p+0x4c)=k*((float*)s)[4]; *(V4*)(p+0x68)=*(V4*)(s+5); *(V4*)(p+0x78)=*(V4*)(s+9); *(V4*)(p+0x88)=*(V4*)(s+13); }
