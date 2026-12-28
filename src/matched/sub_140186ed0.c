int sub_14017d940(__int64);
struct C { virtual void v0(); virtual void v1(); virtual int v2(); };
typedef struct { char p[0x20]; __int64 a; __int64 b; unsigned char fl; char s[0x1b]; unsigned short w; } S;
void sub_140186ed0(C *c, S *s)
{
    int n = c->v2() << 3;
    if (s->fl & 0x10) {
        __int64 d = s->b - s->a;
        n = 0;
        if (d > 0) n = sub_14017d940(d) + 1;
    }
    s->w = n;
}
