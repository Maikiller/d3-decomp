extern const unsigned char g1[];
__int64 sub_140115d80(const unsigned char **s)
{
    const unsigned char *p = s[0];
    const unsigned char *e = p + *(int *)((char *)s + 0xc);
    __int64 n = 0;
    for (; p < e; p++) n += g1[*p];
    return n;
}
