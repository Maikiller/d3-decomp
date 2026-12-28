typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { u8 a:1; u8 b:1; u8 c:1; } F;
int sub_14080a4a0(F f)
{
    if (!f.a && f.b) return 1;
    return 0;
}
