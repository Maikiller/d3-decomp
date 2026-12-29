#include <string.h>
extern "C" void sub_140721b00(void *);
extern "C" void *g_14180aec8;
extern "C" void sub_1407c2920(char *p)
{
 sub_140721b00(p);
 memset(p+0x14,0,4); memset(p+0x18,0,8); memset(p+0x28,0,4); *(void**)(p+0x20)=g_14180aec8; memset(p+0x10,0,4);
}
