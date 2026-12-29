struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool IsInit(); };
extern "C" char *g_141871df8;
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
extern "C" bool sub_140ee7030(char *self)
{
    unsigned b = *(unsigned *)(self + 0x10);
    if (!(b & 2)) return false;
    if (Has(self, 3)) {
        M *m = *(M **)(self + 0x28);
        if (!m) m = *(M **)(g_141871df8 + 0x28);
        if (!m->IsInit()) return false;
    }
    if (Has(self, 4)) {
        M *m = *(M **)(self + 0x30);
        if (!m) m = *(M **)(g_141871df8 + 0x30);
        if (!m->IsInit()) return false;
    }
    return true;
}
