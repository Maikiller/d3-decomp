extern "C" {
unsigned char *sub_140eeec00(int, const void *, unsigned char *);
unsigned char *sub_14092f2b0(int, const void *, unsigned char *);
unsigned char *sub_14092f2b0(int, const void *, unsigned char *);
unsigned char *sub_140b046f0(void *, unsigned char *);
extern char *g_141871f48;
}
struct Unknown {
    char *fields;
    bool empty() const { return fields == 0 || *(__int64 *)(fields + 8) == 0; }
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; Unknown unknown; unsigned has[1];
    const void *a() const { const void *f = *(void *const *)((const char *)this + 0x18); return f ? f : *(void **)(g_141871f48 + 0x18); }
    const void *b() const { const void *f = *(void *const *)((const char *)this + 0x20); return f ? f : *(void **)(g_141871f48 + 0x20); }
    const void *c() const { const void *f = *(void *const *)((const char *)this + 0x28); return f ? f : *(void **)(g_141871f48 + 0x28); }
};
extern "C" unsigned char *sub_140ef3040(Msg *self, unsigned char *target) {
    if (self->has[0] & 0x1) target = sub_140eeec00(1, self->a(), target);
    if (hasbit(self->has, 1)) target = sub_14092f2b0(2, self->b(), target);
    if (hasbit(self->has, 2)) target = sub_14092f2b0(3, self->c(), target);
    if (!self->unknown.empty()) target = sub_140b046f0(&self->unknown, target);
    return target;
}
