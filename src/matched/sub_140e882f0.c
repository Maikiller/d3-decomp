/* 0x140e882f0 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
typedef struct { u64 *data; u64 pad; __int64 n; } A;
typedef struct { u64 *b, *e; } R;
void sub_140e882f0(R *r, A *a) { r->b = a->data; r->e = r->b + a->n; }
