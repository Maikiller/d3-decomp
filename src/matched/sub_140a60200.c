typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#pragma code_seg(".aux")
static __forceinline void sw(u64 *a, u64 *b){ u64 t = *a; *a = *b; *b = t; }
#pragma code_seg()
void sub_140a60200(u64 *a, u64 *b){ sw(&a[0], &b[0]); sw(&a[1], &b[1]); }
