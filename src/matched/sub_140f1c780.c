__forceinline bool has1(unsigned flags) { return (flags >> 1) & 1; }
__forceinline bool has2(unsigned flags) { return (flags >> 2) & 1; }
extern "C" char *g_1418726a8;
void sub_140af9460(int, void *, void *);
void sub_140af93d0(int, unsigned long long , void *);
void sub_140b04570(void *, void *);
void sub_140f1c780(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1) sub_140af9460(0x1, *(void **)(p + 0x18) ? *(void **)(p + 0x18) : *(void **)(g_1418726a8 + 0x18), out);
    if (has1(*(unsigned *)(p + 0x10))) sub_140af93d0(0x2, *(unsigned long long *)(p + 0x20), out);
    if (has2(*(unsigned *)(p + 0x10))) sub_140af9460(0x3, *(void **)(p + 0x28) ? *(void **)(p + 0x28) : *(void **)(g_1418726a8 + 0x28), out);
    char *extra = *(char **)(p + 0x8);
    if (extra && *(void **)(extra + 0x8)) sub_140b04570(p + 0x8, out);
}
