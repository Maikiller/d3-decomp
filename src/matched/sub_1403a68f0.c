#include <string.h>
#pragma intrinsic(strlen)
int sub_140189a90(const char *); int sub_1403a6860(int, int, void *);
int sub_1403a68f0(int a, const char *s, void *c)
{
    if (s && (int)strlen(s)) { int h = sub_140189a90(s); return sub_1403a6860(a, h, c); }
    return 0;
}
