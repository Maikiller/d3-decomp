char * sub_1401844b0(void);
__int64 sub_140c15e30(char *);
__int64 *sub_140c073c0(char * p, __int64 *out) {
    __int64 end = *(__int64 *)(p + 0x8);
    if (!end) end = sub_140c15e30(sub_1401844b0());
    *out = end - *(__int64 *)p;
    return out;
}
