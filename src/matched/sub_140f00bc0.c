extern "C" void sub_140790f60(void *), sub_140af70a0(void **);
extern "C" void *memset(void *, int, unsigned __int64);
struct Msg { void *vt; void *unknown; unsigned has[1]; };
extern "C" void sub_140f00bc0(Msg *m) {
    if (m->has[0] & 0x3f) {
        memset((char *)m + 0x20, 0, 8);
        if ((m->has[0] & 1) && *(void **)((char *)m + 0x18))
            sub_140790f60(*(void **)((char *)m + 0x18));
    }
    memset(m->has, 0, sizeof(m->has));
    void **base = (void **)((char *)m + 0x8);
    if (*base)
        sub_140af70a0(base);
}
