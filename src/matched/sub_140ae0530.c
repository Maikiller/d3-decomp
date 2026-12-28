typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
#pragma code_seg(push, ".hlp")
static __forceinline void sw(float *a, float *b){ float t = *a; *a = *b; *b = t; }
#pragma code_seg(pop)

void sub_140ae0530(float **v, int i, int j){ sw(*v + i, *v + j); }
