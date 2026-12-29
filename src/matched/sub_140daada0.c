#include <string.h>
extern void sub_140d70c60(void *, void *);
int sub_140daada0(char *p)
{
    sub_140d70c60(*(void **)(p + 0xa0), p + 0x3f0);
    memset(p + 0x3f8, 0, 8);
    return 0;
}
