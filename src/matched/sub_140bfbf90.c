typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <emmintrin.h>
#include <string.h>
typedef struct { double d; u8 b; } I; typedef struct { u64 a; double d; u8 b; u8 z[3]; } S;
void sub_140bfbf90(S* s, I* i){ _mm_store_sd(&s->d,_mm_load_sd(&i->d)); s->b=i->b; memset(s->z,0,3); }
