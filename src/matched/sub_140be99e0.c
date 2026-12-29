extern char g_14181d438;
typedef unsigned __int64 U64;
U64 sub_140b726c0(void *, int);
U64 sub_140be99e0(unsigned char x) {
    return (sub_140b726c0(&g_14181d438, 0) & 0xffffffffffffff) | ((U64)x << 0x38);
}
