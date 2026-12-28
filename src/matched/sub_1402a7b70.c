typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
static __forceinline void sw(u64 *a, u64 *b){ u64 t=*a; *a=*b; *b=t; }
void sub_1402a7b70(u64 **v, int i, int j){ sw(&(*v)[i], &(*v)[j]); }
