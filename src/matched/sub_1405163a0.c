typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct S { char p[0x498]; int f498, f49c, f4a0, f4a4; char p2[0xa60 - 0x4a8]; int a60, a64, a68; };
struct E { char p0[8]; int f8, fc, f10; float f14; int f18, f1c, f20, f24; };
void sub_14037a5f0(E *e, float x, int n);
S *sub_140197d90(void *o);
extern int g_count;
extern E *g_arr;
void sub_1405163a0(void *o, float x)
{
    int i = g_count;
    if (i < 0xc0) {
        E *e;
        g_count = i + 1;
        e = &g_arr[i];
        if (e) {
            S *s = sub_140197d90(o);
            e->f14 = x;
            e->f8 = s->a64;
            e->fc = s->a60;
            e->f10 = s->a68;
            e->f18 = s->f498;
            e->f1c = s->f49c;
            e->f20 = s->f4a0;
            e->f24 = s->f4a4;
            sub_14037a5f0(e, x, 10);
        }
    }
}
