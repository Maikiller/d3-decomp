struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(); };
extern "C" char *g_1418087e8;
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 40] & (1u << (i % 40))) != 0; }
extern "C" bool sub_14095d000(char *self)
{
    if (has_bit(self + 0x10, 2)) {
        M *m = *(M **)(self + 0x28);
        if (!(m ? m : *(M **)(g_1418087e8 + 0x28))->v4())
            return false;
    }
    return true;
}
