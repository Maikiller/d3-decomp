inline bool has(char *s, int i) { return (*(unsigned *)(s + 0x10) >> i) & 1; }
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" char *g_1418080e0;
extern "C" void sub_14092ffe0(char *self, void *out)
{
    if (*(unsigned char *)(self + 0x10) & 1) {
        void *s = *(void **)(self + 0x18);
        sub_140af9460(1, s ? s : *(void **)(g_1418080e0 + 0x18), out);
    }
    if (has(self, 1)) {
        void *s = *(void **)(self + 0x20);
        sub_140af9460(2, s ? s : *(void **)(g_1418080e0 + 0x20), out);
    }
    char **u = (char **)(self + 8);
    if (*u && *(__int64 *)(*u + 8) != 0)
        sub_140b04570(u, out);
}
