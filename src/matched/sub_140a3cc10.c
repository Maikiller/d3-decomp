/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
#include <intrin.h>
extern int g;
void sub_140a3cc10(void){ unsigned r[4]; __cpuid((int*)r,1); g=(r[3]>>15)&1; }
