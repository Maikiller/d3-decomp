void sub_1405248d0(char *s, long long *v)
{
    unsigned int f = *(unsigned int *)(s + 0x50);
    long long x;
    if ((unsigned char)(f >> 10) & 1) {
        if (*(long long *)(s + 0xb0) == *v)
            return;
    }
    x = *v;
    *(unsigned int *)(s + 0x50) = f | 0x400;
    *(long long *)(s + 0xb0) = x;
    *(int *)(s + 0x15c) = 1;
}
