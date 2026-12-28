extern "C" {
unsigned char *sub_14097c860(int, const void *, unsigned char *);
unsigned char *sub_1407839c0(int, const void *, unsigned char *);
unsigned char *sub_140984340(int, const void *, unsigned char *);
unsigned char *sub_140b046f0(void *, unsigned char *);
extern char *g_141809b98;
}
struct Unknown {
    char *fields;
    bool empty() const { return fields == 0 || *(__int64 *)(fields + 8) == 0; }
};
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg {
    void *vt; Unknown unknown; unsigned has[1];
    const void *a() const { const void *f = *(void *const *)((const char *)this + 0x18); return f ? f : *(void **)(g_141809b98 + 0x18); }
    const void *b() const { const void *f = *(void *const *)((const char *)this + 0x20); return f ? f : *(void **)(g_141809b98 + 0x20); }
    const void *c() const { const void *f = *(void *const *)((const char *)this + 0x28); return f ? f : *(void **)(g_141809b98 + 0x28); }
};
extern "C" unsigned char *sub_1409d9670(Msg *self, unsigned char *target) {
    if (self->has[0] & 0x1) target = sub_14097c860(1, self->a(), target);
    if (hasbit(self->has, 1)) target = sub_1407839c0(2, self->b(), target);
    if (hasbit(self->has, 2)) target = sub_140984340(3, self->c(), target);
    if (!self->unknown.empty()) target = sub_140b046f0(&self->unknown, target);
    return target;
}
