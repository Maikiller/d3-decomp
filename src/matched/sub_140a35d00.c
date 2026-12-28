typedef unsigned __int64 u64;
typedef struct { int type; int p4; int *off; u64 base; int a, b, c, cnt; char p28[8]; u64 h; } Out;
typedef struct { char p[0x10]; u64 base; u64 end; int *off; char p28[0x10]; u64 h; char p40[8]; int n; } In;
typedef int (*Fn)(Out *);
extern Fn gfp;
int sub_140a35d00(In *in, Out *o, u64 *src)
{
    u64 base = in->base;
    int *off = in->off;
    __int64 n = in->n, i;
    int *pc;
    if (!gfp) return 0;
    o->type = 2;
    o->h = in->h;
    o->a = (int)in->end - (int)in->base;
    o->b = (int)o->base - (int)in->base;
    o->c = (int)(u64)o->off - (int)in->base;
    o->base = base;
    pc = &o->cnt;
    *pc = 0;
    o->off = off;
    for (i = 2; i < n; i += 2) {
        off[i] = (int)src[i] - (int)base;
        off[i + 1] = (int)src[i + 1] - (int)base;
        if (src[i] < base) o->cnt = (int)i;
    }
    *pc = (o->cnt >> 1) + 1;
    if ((int)n > 0) off[0] = -1;
    if ((int)n > 1) off[1] = -1;
    return gfp(o);
}
