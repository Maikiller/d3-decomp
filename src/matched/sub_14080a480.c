typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { u8 a:1; u8 b:2; } F;
int sub_14080a480(F f)
{
    if (f.a && !f.b) return 1;
    return 0;
}
