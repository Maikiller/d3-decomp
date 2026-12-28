typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
__inline int hexv(char c)
{
    if (c>='0'&&c<='9') return c-'0';
    if (c>='a'&&c<='z') return c-'a'+10;
    if (c>='A'&&c<='Z') return c-'A'+10;
    return -1;
}
unsigned char sub_140b1be50(char *s, int len, int *out)
{
    char *e, *p;
    *out = 0;
    if (!len) return 0;
    e = s + len;
    for (p = s; p < e; p++) {
        char c = *p;
        if (!c) return 0;
        *out = (*out << 4) + hexv(c);
    }
    return 1;
}
