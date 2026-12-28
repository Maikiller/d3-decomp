typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { u64 a,b,c; } T;
void sub_1403a7a20(char* p, void* b, u16 i, T* out) { T* a=*(T**)(p+0x20); if(a) *out=a[i]; }
