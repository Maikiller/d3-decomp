typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#include <stdlib.h>
void sub_140c1e800(u32 *h,const u8 *t,u64 len){ u32 k=0;
 switch(len&3){ case 3: k^=t[2]<<16; case 2: k^=t[1]<<8; case 1: k^=t[0]; k*=0xcc9e2d51; k=_rotr(k,17); k*=0x1b873593; *h^=k; } }
