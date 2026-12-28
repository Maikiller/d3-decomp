#include <string.h>
extern void sub_140523580(void *);
extern void sub_140af70a0(void *);

void sub_1408d8b80(void *p) {
    memset((char *)p + 0x18, 0, 0x8);
    sub_140523580((char *)p + 0x20);
    memset((char *)p + 0x10, 0, 0x4);
    void **slot = (void **)((char *)p + 0x8);
    if (*slot)
        sub_140af70a0(slot);
}
