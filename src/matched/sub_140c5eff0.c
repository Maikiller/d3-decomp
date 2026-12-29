#include <string.h>
extern "C" void sub_140c6a160(void *);
void sub_140c5eff0(char *p) {
    memset(p + 0x4a8, 0, 8);
    sub_140c6a160(p + 0x4b0);
    sub_140c6a160(p + 0x530);
}
