typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int x, y; } V;
void sub_140d81e50(u32 n, V *c, int dx, int dy)
{
    u32 k;
    if (dx)
        for (k = 0; k < n; k++)
            c[k].x += dx;
    if (dy)
        for (k = 0; k < n; k++)
            c[k].y += dy;
}
