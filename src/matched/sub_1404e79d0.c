typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { u32 x; float y; } V2;
typedef struct { V2 p; float z; u32 c; } V;
typedef struct { int n; int pad; V *t; } B;
#pragma code_seg(".hlp")
static __inline void set(V2 *o, u32 x, float y) { o->x = x; o->y = y; }
#pragma code_seg()
int sub_1404e79d0(B *b, int i, V2 *out)
{
    V *t;
    if (i < 0 || i >= b->n * 3)
        return 0;
    t = &b->t[i * 3];
    set(&out[0], t[0].p.x, t[0].p.y);
    set(&out[1], t[1].p.x, t[1].p.y);
    set(&out[2], t[2].p.x, t[2].p.y);
    return 1;
}
