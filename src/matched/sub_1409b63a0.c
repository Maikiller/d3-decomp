extern "C" char *g_141809708;
struct M { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual bool IsInitialized(); };
static inline bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
extern "C" bool sub_1409b63a0(char *p) {
    if (has(p, 0)) {
        M *m = *(M **)(p + 0x18);
        if (!(m ? m : *(M **)(g_141809708 + 0x18))->IsInitialized())
            return false;
    }
    if (has(p, 1)) {
        M *m = *(M **)(p + 0x20);
        if (!(m ? m : *(M **)(g_141809708 + 0x20))->IsInitialized())
            return false;
    }
    return true;
}
