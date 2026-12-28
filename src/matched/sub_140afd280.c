typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct F { char pad[0x40]; i64 base40; } F;
typedef struct G { char pad[0x10]; F *f; } G;
u8 sub_140afd280(char *a, char *base, G *g)
{
    return ((u32 *)(*(int *)(a + 0x2c) + base))[(int)(((i64)g - g->f->base40) / 40)] > 0;
}
