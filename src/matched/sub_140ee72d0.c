struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual char ok(); };
extern "C" char *g_141871dc8;
inline bool has(unsigned f) { return (f >> 1) & 1; }
extern "C" bool sub_140ee72d0(char *p) {
    if (*(unsigned *)(p + 0x10) & 0x2) {
        if (has(*(unsigned *)(p + 0x10))) {
            V *m = *(V **)(p + 0x20);
            if (!m) m = *(V **)(g_141871dc8 + 0x20);
            return m->ok() != 0;
        }
        return true;
    }
    return false;
}
