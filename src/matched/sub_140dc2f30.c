extern unsigned sub_140dc2f90(int *, int);
unsigned sub_140dc2f30(int *p)
{
    unsigned v = *p;
    int bits = p[6];
    if (bits < 1) {
        v = sub_140dc2f90(p,1);
        bits = p[6];
    }
    p[6] = bits - 1;
    *p = v*2;
    return v >> 31;
}
