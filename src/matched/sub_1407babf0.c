typedef unsigned char u8;
extern "C" void sub_140af9460(int, void *, void *);
extern "C" void sub_140af9260(int, int, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" char *g_14178f850;
struct U { void *a; void *b; };
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
extern "C" void sub_1407babf0(char *self, void *out)
{
    if (Has(self, 0)) { void *m = *(void **)(self + 0x18); sub_140af9460(1, m ? m : *(void **)(g_14178f850 + 0x18), out); }
    if (Has(self, 1)) { void *m = *(void **)(self + 0x20); sub_140af9460(2, m ? m : *(void **)(g_14178f850 + 0x20), out); }
    if (Has(self, 2)) sub_140af9260(3, *(int *)(self + 0x28), out);
    U **u = (U **)(self + 0x8);
    if (*u && (*u)->b) sub_140b04570(u, out);
}
