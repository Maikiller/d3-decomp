typedef unsigned __int64 u64;
extern "C" u64 sub_140c1da30(char *, u64, int);
extern "C" u64 sub_140b9a180(char *, u64, void *);
extern "C" u64 sub_140bbdbe0(char *dst, u64 size, int *src, void *extra)
{
    u64 n = sub_140c1da30(dst, size, *src);
    if (size)
        dst[n < size ? n : size - 1] = 0;
    u64 rem = n < size ? size - n : 0;
    char *p = n < size ? dst + n : dst;
    return n + sub_140b9a180(p, rem, extra);
}
