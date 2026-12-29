extern "C" char *g_1417a8910;
extern "C" void sub_140af9460(int, const void *, void *);
extern "C" void sub_140af93d0(int, const void *, void *);
extern "C" void sub_140af92f0(int, const void *, void *);
extern "C" void sub_140b04570(void *, void *);
__forceinline bool has(const char *p, unsigned mask) { return (*(const unsigned *)(p + 0x10) & mask) != 0; }
struct Unknown {
    char *p;
    bool empty() const { return !p || !*(__int64 *)(p + 8); }
};

extern "C" void sub_14084d7a0(char *self, void *out)
{
    if (has(self, 0x1))
        sub_140af93d0(0x1, *(void **)(self + 0x18), out);
    if (has(self, 0x2))
        sub_140af92f0(0x2, *(void **)(self + 0x20), out);
    if (has(self, 0x4))
        sub_140af92f0(0x3, *(void **)(self + 0x28), out);
    if (has(self, 0x8)) {
        void *m = *(void **)(self + 0x30);
        sub_140af9460(0x4, m ? m : *(void **)(g_1417a8910 + 0x30), out);
    }
    Unknown *u = (Unknown *)(self + 0x8);
    if (!u->empty())
        sub_140b04570(u, out);
}
