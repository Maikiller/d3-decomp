struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(); };
extern "C" char *g_14180b030;
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 72] & (1u << (i % 72))) != 0; }
extern "C" bool sub_140b0bd70(char *self)
{
    if (has_bit(self + 0x10, 8)) {
        M *m = *(M **)(self + 0x48);
        if (!(m ? m : *(M **)(g_14180b030 + 0x48))->v4())
            return false;
    }
    return true;
}
