typedef struct { int r, g, b, a; } C;
C *sub_140b3cac0(C *c, int r, int g, int b, int a)
{
    c->r = r > 255 ? 255 : (r < 0 ? 0 : r);
    c->g = g > 255 ? 255 : (g < 0 ? 0 : g);
    c->b = b > 255 ? 255 : (b < 0 ? 0 : b);
    c->a = a > 255 ? 255 : (a < 0 ? 0 : a);
    return c;
}
