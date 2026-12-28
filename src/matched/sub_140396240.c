typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <emmintrin.h>
typedef struct { __m128 a,b,c,d; } M;
extern const __m128 k_1413ef850,k_1413ef860,k_1413ef870,k_1413ef880; extern const double k_1413ef890;
void sub_140396240(char *p){ D(p,0)=0xffffffff; D(p,0x60)=0;
 _mm_storeu_ps((float*)(p+4),k_1413ef850); _mm_storeu_ps((float*)(p+0x14),k_1413ef860);
 _mm_storeu_ps((float*)(p+0x24),k_1413ef870); _mm_storeu_ps((float*)(p+0x34),k_1413ef880);
 *(double*)(p+0x44)=k_1413ef890; Q(p,0x58)=0; D(p,0x50)=0; }
