#include <string.h>
extern "C" void sub_1407909f0(void *);
extern "C" void sub_140af70a0(void *);
extern "C" void sub_140791dc0(char *p)
{
    if (*(unsigned char *)(p + 0x10) & 7) {
        memset(p + 0x20, 0, 0xc);
        if (*(unsigned char *)(p + 0x10) & 1) {
            void *s = *(void **)(p + 0x18);
            if (s)
                sub_1407909f0(s);
        }
    }
    memset(p + 0x10, 0, 4);
    __int64 *u = (__int64 *)(p + 8);
    if (*u)
        sub_140af70a0(u);
}
