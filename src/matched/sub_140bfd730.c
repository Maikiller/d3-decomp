typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <emmintrin.h>
typedef struct { double d; u8 b; } S;
S* sub_140bfd730(S* a, S* s){ u8 b=s->b; _mm_store_sd(&a->d,_mm_load_sd(&s->d)); a->b=b; return a; }
