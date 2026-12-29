typedef unsigned char u8;
extern "C" u8 *sub_140752130(int, int, u8 *);
extern "C" u8 *sub_1407521a0(int, int, u8 *);
extern "C" u8 *sub_140b046f0(void *, u8 *);
struct U { void *a; void *b; };
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
extern "C" u8 *sub_1408740c0(char *self, u8 *t)
{
    if (Has(self, 0)) t = sub_140752130(1, *(int *)(self + 0x18), t);
    if (Has(self, 1)) t = sub_1407521a0(2, *(int *)(self + 0x1c), t);
    U **u = (U **)(self + 0x8);
    if (*u && (*u)->b) return sub_140b046f0(u, t);
    return t;
}
