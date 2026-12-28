void sub_140522bf0(char *s, int a, int b, int c)
{
    *(int *)(s + 0x10) = a;
    *(int *)(s + 0x8) = b;
    *(int *)(s + 0xc) = c;
    *(long long *)(s + 0xa4) = 1;
}
