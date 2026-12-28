typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <intrin.h>
typedef struct { volatile s64* l; } S;
S* sub_140bfb1e0(S* s, volatile s64* l){ s->l=l; while(_InterlockedExchange64(l,(s64)l)){ do { _mm_pause(); } while(*l); } return s; }
