typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#include <string.h>
#pragma intrinsic(strcmp)
char sub_140c490d0(const char *a,const char *b){ if(a&&b) return strcmp(a,b)==0; if(!a&&!b) return 1; return 0; }
