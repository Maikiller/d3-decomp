typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <string.h>
#pragma intrinsic(strlen, strcpy)
void sub_14072e8e0(void*); char *sub_1401757a0(u64, int, int, int);
typedef struct { char *p; char q[0xc]; int n; } S;
void sub_14072ec10(S *s, const char *str)
{
    sub_14072e8e0(s);
    u32 n = (u32)strlen(str) + 1;
    s->n = n;
    s->p = sub_1401757a0(n, 4, 0, 0);
    strcpy(s->p, str);
}
