typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <intrin.h>
typedef struct { volatile s64* l; } S;
void sub_140bfb410(S* s){ volatile s64* l=s->l; _ReadWriteBarrier(); *l=0; }
