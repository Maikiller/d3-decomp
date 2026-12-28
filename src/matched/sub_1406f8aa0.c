struct W { char p[0x10]; unsigned __int64 end; unsigned __int64 pos; };
struct I { char p[0x4c]; short bits; };
#include <string.h>
#pragma intrinsic(strlen)
extern "C" void sub_14018a0d0(W*);
extern "C" void sub_14018a1e0(W*, const char*, unsigned __int64);
extern "C" int sub_1406f8aa0(void* u, const char* str, I* info, W* c)
{
    unsigned len = (unsigned)strlen(str);
    if ((((__int64)info->bits + 7) & ~7i64) + (unsigned __int64)len * 8 + c->pos > c->end)
        return 0;
    sub_14018a0d0(c);
    sub_14018a1e0(c, str, len);
    return 1;
}
