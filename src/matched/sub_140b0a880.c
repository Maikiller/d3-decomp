#include <string.h>
void sub_140adb4a0(char *), sub_140523580(char *), sub_140af70a0(char *);
void sub_140b0a880(char *p) {
    sub_140adb4a0(p + 8);
    *(unsigned char *)(p + 0x50) = 0;
    sub_140523580(p + 0x38);
    memset(p + 0x30, 0, 4);
    if (*(void **)(p + 0x28)) sub_140af70a0(p + 0x28);
}
