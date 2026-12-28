#include <string.h>
#pragma intrinsic(strcpy)
void f(void*a,char*s,char*o){ const char*p=*(const char**)(s+0x18); if(!p) *o=0; else strcpy(o,p); }
