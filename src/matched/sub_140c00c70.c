#include <string.h>
extern "C" void sub_140c213d0(void *);
extern "C" void sub_140c00c70(char *p)
{
    sub_140c213d0(p + 0x20);
    memset(p, 0, 8);
    memset(p + 8, 0, 8);
}
