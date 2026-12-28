struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool v4(); };
extern "C" char *g_1417b8f18;
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" bool sub_1408802e0(char *self)
{
    unsigned int has = *(unsigned int *)(self + 0x10);
    if (!(has & 1))
        return false;
    if (has_bit(self + 0x10, 1)) {
        M *m = *(M **)(self + 0x18);
        if (!(m ? m : *(M **)(g_1417b8f18 + 0x18))->v4())
            return false;
    }
    return true;
}
