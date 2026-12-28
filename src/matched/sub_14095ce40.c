static __forceinline bool has(const unsigned& x, unsigned i) { return ((x >> i) & 1u) == 1u; }
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual bool e(); };
extern "C" char* g_141808800;
extern "C" bool sub_14095ce40(char* o) {
    unsigned f = *(unsigned*)(o + 0x10);
    if (f & 1) {
        if (has(f, 2)) { V* p = *(V**)(o + 0x20); if (!p) p = *(V**)(g_141808800 + 0x20); return p->e() != 0; }
        return true;
    }
    return false;
}
