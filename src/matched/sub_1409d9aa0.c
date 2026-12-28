#include <string.h>
void sub_140721b00(void*);
extern void* g_14180aec8;
void sub_1409d9aa0(char* m){ sub_140721b00(m); *(int*)(m+0x14)=0; *(__int64*)(m+0x18)=0; *(void**)(m+0x20)=g_14180aec8; *(__int64*)(m+0x40)=0; memset(m+0x10,0,4); }
