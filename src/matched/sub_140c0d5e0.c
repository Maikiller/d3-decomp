typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u32 a; u32 k; } E;
void sub_140c0d5e0(E** a, s64 top, s64 hole, E** v){ s64 p; while(hole>top){ p=(hole-1)>>1; if(!(a[p]->k > (*v)->k)) break; a[hole]=a[p]; hole=p; } a[hole]=*v; }
