struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(); };
extern "C" char *g_141809ba8;
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 48] & (1u << (i % 48))) != 0; }
extern "C" bool sub_1409cf8c0(char *self)
{
    if (has_bit(self + 0x10, 3)) {
        M *m = *(M **)(self + 0x30);
        if (!(m ? m : *(M **)(g_141809ba8 + 0x30))->v4())
            return false;
    }
    return true;
}
