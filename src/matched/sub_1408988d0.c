inline bool has(char *s, int i) { return (*(unsigned *)(s + 0x10) >> i) & 1; }
extern "C" void *sub_14088a6f0(int, void *, void *);
extern "C" void *sub_140b046f0(void *, void *);
extern "C" char *g_1417c40b8;
extern "C" void *sub_1408988d0(char *self, void *t)
{
    if (*(unsigned char *)(self + 0x10) & 1) {
        void *s = *(void **)(self + 0x18);
        t = sub_14088a6f0(1, s ? s : *(void **)(g_1417c40b8 + 0x18), t);
    }
    if (has(self, 1)) {
        void *s = *(void **)(self + 0x20);
        t = sub_14088a6f0(2, s ? s : *(void **)(g_1417c40b8 + 0x20), t);
    }
    if (has(self, 2)) {
        void *s = *(void **)(self + 0x28);
        t = sub_14088a6f0(3, s ? s : *(void **)(g_1417c40b8 + 0x28), t);
    }
    char **u = (char **)(self + 8);
    if (*u && *(__int64 *)(*u + 8) != 0)
        return sub_140b046f0(u, t);
    return t;
}
