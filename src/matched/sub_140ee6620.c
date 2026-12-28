extern "C" void sub_140790f60(void *), sub_14095c560(void *), sub_140af70a0(void **);
extern "C" void *memset(void *, int, unsigned __int64);
inline bool hasbit(const unsigned *h, int i) { return (h[i / 32] & (1u << (i % 32))) != 0; }
struct Msg { void *vt; void *unknown; unsigned has[1]; void *a; void *b; };
extern "C" void sub_140ee6620(Msg *m) {
    if (m->has[0] & 0x3) {
        if ((m->has[0] & 1) && *(void **)((char *)m + 0x18))
            sub_140790f60(*(void **)((char *)m + 0x18));
        if (hasbit(m->has, 1) && *(void **)((char *)m + 0x20))
            sub_14095c560(*(void **)((char *)m + 0x20));
    }
    memset(m->has, 0, sizeof(m->has));
    void **base = (void **)((char *)m + 0x8);
    if (*base)
        sub_140af70a0(base);
}
