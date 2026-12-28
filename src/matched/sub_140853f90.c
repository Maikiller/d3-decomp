#include <string.h>
extern "C" void sub_140523580(void *);
extern "C" void sub_140af70a0(void *);
extern "C" void sub_140853f90(char *p) {
    sub_140523580(p + 0x18);
    sub_140523580(p + 0x30);
    memset(p + 0x10, 0, 4);
    unsigned __int64 *s = (unsigned __int64 *)(p + 0x8);
    if (*s) sub_140af70a0(s);
}
