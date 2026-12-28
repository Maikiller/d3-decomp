typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#pragma pack(push,2)
typedef struct { u64 a; u16 b; u32 d; u16 e; u64 c; u64 f; u32 h; u64 g; } T;
#pragma pack(pop)
T* sub_14039b5f0(T* t, u64 a, char* s) { t->a=a; t->b=*(u16*)(s+0x44)&0xfff; t->c=(u64)-1; t->d=0; t->e=0; t->f=0; t->g=0; t->h=0; return t; }
