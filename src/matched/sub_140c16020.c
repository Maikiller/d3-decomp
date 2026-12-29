extern void sub_140c14c40(__int64 *);
__int64 *sub_140c16020(__int64 *dst, __int64 *src) {
    if (*dst != -1) sub_140c14c40(dst);
    __int64 value = *src;
    *src = -1;
    *dst = value;
    return dst;
}
