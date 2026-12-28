typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
#include <string.h>
#pragma intrinsic(strlen)
void sub_1408c9890(char**a,char**b,u64*c){ u32 n; *a=*b; n=(u32)strlen(*a)+1; *b+=n; *c-=n; }
