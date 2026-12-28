typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
int sub_14017d940(int); void sub_140189990(int*,int*,void*);
struct C { virtual void v0(); virtual void v1(); virtual int v2(); };
typedef struct { char p[0x20]; int a; char q[4]; int b; char r[4]; u32 fl; char s[0x18]; u16 w; char t[0xa]; void *x; } S;
void sub_140187ae0(C *c, S *s)
{
    int n = c->v2() << 3;
    if (s->x) {
        int a, b;
        s->fl |= 0x10;
        sub_140189990(&a, &b, s->x);
        s->a = a; s->b = b;
        if (a != b) n = sub_14017d940(b - a) + 1;
        else { s->w = 1; return; }
    }
    s->w = n;
}
