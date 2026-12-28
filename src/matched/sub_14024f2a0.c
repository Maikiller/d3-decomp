typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
typedef struct { u8 p0[56]; int a; u16 b; u8 p1[2138]; } E;
typedef struct { u8 p[0x100]; u32 n; u8 p1[4]; u16 x; u8 p2[2]; u32 y; u8 p3[2]; u16 z; u32 w; u8 p4[8]; E *e; } S;
void sub_14024f2a0(S *s)
{
    u16 i;
    if (s) {
        s->x = 0xffff;
        s->y = 0;
        s->z = 0;
        s->w = s->n;
        for (i = 0; i < s->n; ) {
            E *e = &s->e[i++];
            e->a = -1;
            e->b = i;
        }
        s->e[s->n - 1].b = 0xffff;
    }
}
