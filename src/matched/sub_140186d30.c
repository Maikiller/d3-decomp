int sub_14017d940(int);
struct C { virtual void v0(); virtual void v1(); virtual int v2(); };
typedef struct { char p[0x20]; int a; char q[4]; int b; char r[4]; unsigned char fl; char s[0x1b]; unsigned short w; } S;
void sub_140186d30(C *c, S *s)
{
    int n = c->v2() << 3;
    if (s->fl & 0x10) {
        n = 0;
        if (s->b - s->a > 0) n = sub_14017d940(s->b - s->a) + 1;
    }
    s->w = n;
}
