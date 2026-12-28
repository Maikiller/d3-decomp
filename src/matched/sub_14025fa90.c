typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u32 *p; u64 x,y;} B;
typedef struct{ u16 idx; u8 lo; u8 hi:4; u8 top:4; u16 w; } E;
int sub_14025fa90(u32 i, E **tab, B *base, u32 max, E **out1, u32 *out2, u32 **out3)
{
    E *e;
    if (i <= max && (e = tab[i]) != 0) {
        *out2 = (e->hi<<8) + e->lo;
        *out1 = e;
        *out3 = base[e->idx >> 13].p + ((e->top<<16) + e->w);
        return 1;
    }
    return 0;
}
