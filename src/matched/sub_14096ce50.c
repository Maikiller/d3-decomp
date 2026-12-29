extern "C" char *g_141808a58;
extern "C" void sub_140af9460(int, const void *, void *);
extern "C" void sub_140af9030(int, bool, void *);
extern "C" void sub_140af9710(int, unsigned, void *);
extern "C" void sub_140b04570(void *, void *);
__forceinline bool has(const char *p, unsigned mask) { return (*(const unsigned *)(p + 0x10) & mask) != 0; }
struct Unknown {
    char *p;
    bool empty() const { return !p || !*(__int64 *)(p + 8); }
};

extern "C" void sub_14096ce50(char *self, void *out)
{
    if (has(self, 0x1)) {
        void *m = *(void **)(self + 0x18);
        sub_140af9460(0x1, m ? m : *(void **)(g_141808a58 + 0x18), out);
    }
    if (has(self, 0x2))
        sub_140af9030(0x2, *(bool *)(self + 0x20), out);
    if (has(self, 0x4))
        sub_140af9030(0x3, *(bool *)(self + 0x21), out);
    if (has(self, 0x8))
        sub_140af9710(0x4, *(unsigned *)(self + 0x24), out);
    Unknown *u = (Unknown *)(self + 0x8);
    if (!u->empty())
        sub_140b04570(u, out);
}
