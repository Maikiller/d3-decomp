typedef unsigned int u32;
static __forceinline bool has_bit1(u32 h) { return (h >> 1) & 1; }
extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140af94e0(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" void sub_14085d040(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 0x1) sub_140af92b0(0x1, *(int *)(p + 0x18), out);
    if (has_bit1(*(u32 *)(p + 0x10))) sub_140af94e0(0x2, *(int *)(p + 0x1c), out);
    char **u = (char **)(p + 0x8);
    if (*u && *(unsigned __int64 *)(*u + 0x8) != 0x0) sub_140b04570(u, out);
}
