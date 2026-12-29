typedef unsigned char u8;
extern "C" u8 *sub_14072d460(int, void *, u8 *);
extern "C" u8 *sub_140af8830(unsigned, u8 *);
extern "C" u8 *sub_140b046f0(void *, u8 *);
struct U { void *a; void *b; };
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
__forceinline u8 *WriteVar(unsigned v, u8 *t) { if (v < 0x80) { *t = (u8)v; return t + 1; } return sub_140af8830(v, t); }
__forceinline u8 *WriteInt(unsigned v, u8 *t) { *t++ = 0x10; return WriteVar(v, t); }
extern "C" u8 *sub_14094bbe0(char *self, u8 *t)
{
    if (Has(self, 0)) t = sub_14072d460(1, *(void **)(self + 0x18), t);
    if (Has(self, 1)) t = WriteInt(*(unsigned *)(self + 0x20), t);
    U **u = (U **)(self + 0x8);
    if (*u && (*u)->b) return sub_140b046f0(u, t);
    return t;
}
