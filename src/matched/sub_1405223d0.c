void sub_1405223d0(char *s, int v)
{
    unsigned int f = *(unsigned int *)(s + 0xa8);
    *(unsigned int *)(s + 0xa8) = v ? f | 8 : f & ~8u;
}
