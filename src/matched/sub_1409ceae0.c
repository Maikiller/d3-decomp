struct Bits {
    unsigned v;
    __forceinline bool b0() const { return (v & 0x1u) != 0; }
    __forceinline bool b1() const { return (v & 0x2u) != 0; }
    __forceinline bool b2() const { return (v & 0x4u) != 0; }
    __forceinline bool b3() const { return (v & 0x8u) != 0; }
};
#include <string.h>
extern "C" void sub_1409ce550(void *);
extern "C" void sub_1409ce8a0(void *);
extern "C" void sub_1409ce8a0(void *);
extern "C" void sub_140af70a0(void *);
struct Meta {
    void *p;
    __forceinline void clear() { if (p) sub_140af70a0(this); }
};
void sub_1409ceae0(char *m)
{
    if ((*(unsigned *)(m + 0x10) & 0xfu) != 0) {
        if (((Bits *)(m + 0x10))->b0()) {
            void *s = *(void **)(m + 0x18);
            if (s)
                sub_1409ce550(s);
        }
        if (((Bits *)(m + 0x10))->b1()) {
            void *s = *(void **)(m + 0x20);
            if (s)
                sub_1409ce8a0(s);
        }
        if (((Bits *)(m + 0x10))->b2()) {
            void *s = *(void **)(m + 0x28);
            if (s)
                sub_1409ce8a0(s);
        }
        *(__int64 *)(m + 0x30) = 0;
    }
    memset(m + 0x10, 0, 0x4);
    ((Meta *)(m + 0x8))->clear();
}
