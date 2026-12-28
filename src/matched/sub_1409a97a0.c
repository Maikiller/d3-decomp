typedef unsigned int u32;
static __forceinline bool has_bit(u32 h, int i) { return (h >> i) & 1; }
extern "C" char *sub_140752130(int, int, char *);
extern "C" char *sub_140b046f0(void *, char *);
extern "C" char *sub_1409a97a0(char *p, char *out) {
    if (*(unsigned char *)(p + 0x10) & 0x1) out = sub_140752130(0x1, *(int *)(p + 0x18), out);
    if (has_bit(*(u32 *)(p + 0x10), 1)) out = sub_140752130(0x2, *(int *)(p + 0x1c), out);
    if (has_bit(*(u32 *)(p + 0x10), 2)) out = sub_140752130(0x3, *(int *)(p + 0x20), out);
    char **u = (char **)(p + 0x8);
    if (*u && *(unsigned __int64 *)(*u + 0x8) != 0x0) return sub_140b046f0(u, out);
    return out;
}
