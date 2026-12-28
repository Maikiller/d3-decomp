typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { u32 a[4]; } V;
void sub_1403a5480(char* p, V* v) { *(V*)(p+0x428)=*v; }
