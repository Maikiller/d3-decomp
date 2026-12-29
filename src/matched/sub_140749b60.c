extern "C" int sub_140b01e10(void *);
extern "C" int sub_140af83c0(unsigned);
struct U { void *a; void *b; };
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
__forceinline int V32(unsigned v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
__forceinline int I32(int v) { if (v < 0) return 10; return V32((unsigned)v); }
extern "C" int sub_140749b60(char *self)
{
    int n = 0;
    if (*(unsigned *)(self + 0x10) & 0xff) {
        if (Has(self, 0)) n = 5;
        if (Has(self, 1)) n += 1 + I32(*(int *)(self + 0x1c));
    }
    U **u = (U **)(self + 0x8);
    if (*u && (*u)->b) n += sub_140b01e10(u);
    *(int *)(self + 0x14) = n;
    return n;
}
