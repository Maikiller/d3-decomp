typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#pragma code_seg(".aux")
struct L{void*h; int n; __forceinline L(){h=0;} ~L();}; struct M{L l; __forceinline M(){ l.h=0; l.n=0;} ~M();}; struct N{M m; __forceinline N(){} ~N();}; struct S{char pad[0x18]; N m; S(); virtual ~S();};
#pragma code_seg()
S::S(){} /* sub_14051b600 */
