inline bool has(char *s, int i) { return (*(unsigned *)(s + 0x10) >> i) & 1; }
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af9710(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" char *g_141871df8;
extern "C" void sub_140eebb60(char *self, void *out)
{
    if (*(unsigned char *)(self + 0x10) & 1) {
        void *s = *(void **)(self + 0x18);
        sub_140af9460(1, s ? s : *(void **)(g_141871df8 + 0x18), out);
    }
    if (has(self, 1)) {
        void *s = *(void **)(self + 0x20);
        sub_140af9460(2, s ? s : *(void **)(g_141871df8 + 0x20), out);
    }
    if (has(self, 2))
        sub_140af9710(3, *(int *)(self + 0x40), out);
    if (has(self, 3)) {
        void *s = *(void **)(self + 0x28);
        sub_140af9460(4, s ? s : *(void **)(g_141871df8 + 0x28), out);
    }
    if (has(self, 4)) {
        void *s = *(void **)(self + 0x30);
        sub_140af9460(5, s ? s : *(void **)(g_141871df8 + 0x30), out);
    }
    if (has(self, 5)) {
        void *s = *(void **)(self + 0x38);
        sub_140af9460(0x64, s ? s : *(void **)(g_141871df8 + 0x38), out);
    }
    char **u = (char **)(self + 8);
    if (*u && *(__int64 *)(*u + 8) != 0)
        sub_140b04570(u, out);
}
