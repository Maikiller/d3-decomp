typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
#pragma code_seg(push, ".hlp")
static __forceinline void sw(double *a, double *b){ double t = *a; *a = *b; *b = t; }
#pragma code_seg(pop)

void sub_140ae0550(double **v, int i, int j){ sw(*v + i, *v + j); }
