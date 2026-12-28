#define CMPU(a, b) ((a) > (b) ? 1 : ((a) < (b) ? -1 : 0))
int sub_140da2990(const unsigned *a, const unsigned *b)
{
    unsigned x = *a, y = *b;
    unsigned u = x & 0x7fffffff, v = y & 0x7fffffff;
    if (u == v) return CMPU(x, y);
    return CMPU(u, v);
}
