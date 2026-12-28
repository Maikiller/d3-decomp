typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <intrin.h>
struct F { long v; };
struct A { volatile long v; long or_(F f) { return _InterlockedOr(&v, f.v); } };
long sub_140178f90(A *p, const F *v) { return p->or_(*v); }
