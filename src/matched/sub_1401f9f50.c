#include <string.h>
#pragma intrinsic(strlen)
const char *sub_1401eba00(void *);
const void *sub_1401f9f50(char *a)
{
    const char *s = sub_1401eba00(a);
    if (s && (int)strlen(s)) return s;
    if (*(int *)(a + 0xc34) && !(*(int *)(a + 0xc58) & 0x4000)) return *(void **)(a + 0xa60);
    return 0;
}
