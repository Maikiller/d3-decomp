typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <string.h>
void sub_140bfbf70(char* s){ memset(s+3,0,8); memset(s+11,0,8); s[19]=0; *(u16*)s=1; s[2]=0; *(u64*)(s+20)=(u64)-1; }
