struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(); };
extern "C" char *g_1417a8920;
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 64] & (1u << (i % 64))) != 0; }
extern "C" bool sub_140845ee0(char *self)
{
    if (has_bit(self + 0x10, 5)) {
        M *m = *(M **)(self + 0x40);
        if (!(m ? m : *(M **)(g_1417a8920 + 0x40))->v4())
            return false;
    }
    return true;
}
