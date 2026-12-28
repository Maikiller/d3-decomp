#include <string.h>
extern "C" void sub_140790f60(void *), sub_14064c610(void *), sub_140af70a0(void **);
extern "C" void sub_140f00a60(char *p) {
    unsigned bits = *(unsigned *)(p + 0x10);
    if (bits & 0x5) {
        if ((bits & 1) && *(void **)(p + 0x18))
            sub_140790f60(*(void **)(p + 0x18));
        *(p + 0x38) = 0;
    }
    sub_14064c610(p + 0x20);
    memset(p + 0x10, 0, 4);
    void **base = (void **)(p + 0x8);
    if (*base)
        sub_140af70a0(base);
}
