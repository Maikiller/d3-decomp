typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u16 flags; char p0[0xe]; int x, y; char p1[0x18]; } Pt;
typedef struct { int x, y; } V;
typedef struct { char p0[0x1c]; int num; Pt *points; } Hints;
typedef struct { void *c; V *points; char *tags; } Outline;
void sub_140d76500(Hints *h, Outline *o)
{
    Pt *p = h->points;
    Pt *limit = p + h->num;
    V *vec = o->points;
    char *tag = o->tags;
    for (; p < limit; p++, vec++, tag++) {
        vec->x = p->x;
        vec->y = p->y;
        if (p->flags & 1)
            *tag = 0;
        else if (p->flags & 2)
            *tag = 2;
        else
            *tag = 1;
    }
}
