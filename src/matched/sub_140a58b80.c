#include <string.h>
extern "C" void sub_140721b00(void *);
extern "C" void *g_14180aec8;
extern "C" void sub_140a58b80(char *p)
{
 sub_140721b00(p);
 memset(p+0x34,0,8); memset(p+0x3c,0,4); memset(p+0x48,0,4); *(void**)(p+0x40)=g_14180aec8; memset(p+0x30,0,4);
}
