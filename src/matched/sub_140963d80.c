#include <string.h>
extern "C" void sub_140790f60(void *), sub_140af70a0(void **);
inline bool hasSecond(unsigned flags) { return (flags >> 1) & 1; }
extern "C" void sub_140963d80(char *p) {
    unsigned bits = *(unsigned *)(p + 0x10);
    if (bits & 0x3) {
        *(__int64 *)(p + 0x18) = 0;
        if (hasSecond(bits) && *(void **)(p + 0x20))
            sub_140790f60(*(void **)(p + 0x20));
    }
    memset(p + 0x10, 0, 4);
    void **base = (void **)(p + 0x8);
    if (*base)
        sub_140af70a0(base);
}
