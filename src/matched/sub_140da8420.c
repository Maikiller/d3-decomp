void sub_140da8420(int *c, int big)
{
    int v;
    if (big) {
        c[0] = 12;
        c[4] = 0x100;
        c[5] = 0x1e;
    } else {
        c[0] = 6;
        c[4] = 0x20;
        c[5] = 2;
    }
    v = 1 << c[0];
    c[1] = v;
    c[2] = v / 2;
    c[3] = c[0] - 6;
}
