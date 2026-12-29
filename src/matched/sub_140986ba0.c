struct Bits {
    unsigned v;
    __forceinline bool b0() const { return (v & 0x1u) != 0; }
    __forceinline bool b1() const { return (v & 0x2u) != 0; }
    __forceinline bool b2() const { return (v & 0x4u) != 0; }
    __forceinline bool b3() const { return (v & 0x8u) != 0; }
};
#include <string.h>
extern "C" void sub_140938e90(void *);
extern "C" void sub_140af70a0(void *);
struct SS { char *p; __int64 n; };
extern "C" SS *g_14180aec8;
struct Meta {
    void *p;
    __forceinline void clear() { if (p) sub_140af70a0(this); }
};
void sub_140986ba0(char *m)
{
    if ((*(unsigned *)(m + 0x10) & 0x1fu) != 0) {
        memset(m + 0x28, 0, 0x14);
        if (((Bits *)(m + 0x10))->b0()) {
            void *s = *(void **)(m + 0x18);
            if (s)
                sub_140938e90(s);
        }
        if (((Bits *)(m + 0x10))->b1()) {
            SS *s = *(SS **)(m + 0x20);
            if (s != g_14180aec8) {
                *s->p = 0;
                s->n = 0;
            }
        }
    }
    memset(m + 0x10, 0, 0x4);
    ((Meta *)(m + 0x8))->clear();
}
