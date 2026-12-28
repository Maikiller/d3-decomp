typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_1401eb670(void *o, u8 b);
u32 sub_1401c9800(void);
void sub_1405d9530(void *p, float y);
struct O { char p[0x4a8]; u32 color; char p2[0xa60 - 0x4ac]; u32 a60, a64; };
void sub_1405d9480(O *o, u8 b, float *f)
{
    sub_1401eb670(o, b);
    if ((u8)(((o->color >> 24) * b * 0x10203) >> 24)) {
        float x = *f;
        float y = 1.5f - x * 2.5f;
        *f = x + 3.5f;
        if (o->a64 != o->a60) {
            u32 r = sub_1401c9800();
            u32 c = o->a64;
            if (r > c) o->a60 = c;
            sub_1405d9530((char *)o + 0x30, y);
        }
    }
}
