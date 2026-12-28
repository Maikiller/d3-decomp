#include <string.h>
int sub_140c5b460(const void* s, unsigned __int64 n, char* d, unsigned __int64 off){ if(n != 12) return 1; *(unsigned short*)(d + off) = 0xc00; memcpy(d + off + 2, s, 12); return 0; }
