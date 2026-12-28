unsigned long long sub_1405d3810(void *, void *);
int sub_1405d3c20(void *a, void *b, unsigned int *out)
{
    unsigned int x = (unsigned int)sub_1405d3810(a, b);
    if (x == 0xffff) return 0;
    out[0] = (unsigned char)x;
    out[1] = (unsigned char)((x & 0xffffui64) >> 8);
    return 1;
}
