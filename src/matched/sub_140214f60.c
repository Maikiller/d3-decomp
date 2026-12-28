extern unsigned char sub_1406e9e30(void *);

unsigned char sub_140214f60(int *p)
{
    if (*p != 7) return *p != -1;
    if (!p[4] && sub_1406e9e30(p + 20)) return 0;
    return 1;
}
