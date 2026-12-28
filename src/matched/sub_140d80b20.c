typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int x, y; } V;
typedef struct { V *orgs; V *curs; } W;
void sub_140d80b20(W *w, u32 p1, u32 p2, u32 p)
{
    u32 i;
    int dx;
    dx = w->curs[p].x - w->orgs[p].x;
    if (dx != 0) {
        for (i = p1; i < p; i++)
            w->curs[i].x += dx;
        for (i = p + 1; i <= p2; i++)
            w->curs[i].x += dx;
    }
}
