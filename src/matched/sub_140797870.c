static __forceinline bool has(const unsigned& x, unsigned i) { return ((x >> i) & 1u) == 1u; }
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual bool e(); };
extern "C" char* g_14178f5c8;
extern "C" bool sub_140797870(char* o) {
    unsigned f = *(unsigned*)(o + 0x10);
    if (f & 1) {
        if (has(f, 2)) { V* p = *(V**)(o + 0x20); if (!p) p = *(V**)(g_14178f5c8 + 0x20); return p->e() != 0; }
        return true;
    }
    return false;
}
