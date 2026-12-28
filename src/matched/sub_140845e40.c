struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(); };
extern "C" char *g_1417a88f8;
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 112] & (1u << (i % 112))) != 0; }
extern "C" bool sub_140845e40(char *self)
{
    if (has_bit(self + 0x10, 14)) {
        M *m = *(M **)(self + 0x70);
        if (!(m ? m : *(M **)(g_1417a88f8 + 0x70))->v4())
            return false;
    }
    return true;
}
