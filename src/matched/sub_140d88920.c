int sub_140d88920(const unsigned *a, const unsigned *b)
{
    unsigned x = (a[0] << 16) | a[1];
    unsigned y = (b[0] << 16) | b[1];
    if (x > y) return 1;
    return x < y ? -1 : 0;
}
