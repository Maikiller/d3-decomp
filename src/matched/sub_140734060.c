void sub_140189770(char *, void *, int, int, int, int);

char *sub_140734060(char *p, void *q, int a, int b, int c, int d, int value)
{
    sub_140189770(p, q, a, b, c, d);
    *(int *)(p + 0x50) = value;
    return p;
}
