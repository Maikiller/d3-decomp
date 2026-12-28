typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
static __forceinline void sw(u8 *a, u8 *b){ u8 t = *a; *a = *b; *b = t; }
void sub_140ae0570(u8 **v, int i, int j){ sw(*v + i, *v + j); }
