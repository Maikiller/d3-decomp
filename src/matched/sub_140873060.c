struct U { char *p; };
extern "C" void sub_140af92f0(int, void *, void *);
extern "C" void sub_140af92b0(int, int, void *);
extern "C" void sub_140b04570(U *, void *);
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
static inline bool empty(const U *u) { return u->p == 0 || *(long long *)(u->p + 0x8) == 0; }
extern "C" void sub_140873060(char *self, void *out)
{
    if (has_bit(self + 0x10, 0))
        sub_140af92f0(1, *(void **)(self + 0x18), out);
    if (has_bit(self + 0x10, 1))
        sub_140af92b0(2, *(int *)(self + 0x20), out);
    if (!empty((U *)(self + 0x8)))
        sub_140b04570((U *)(self + 0x8), out);
}
