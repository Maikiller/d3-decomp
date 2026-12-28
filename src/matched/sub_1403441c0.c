typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{ int k; int x[3]; double y; } E;
void sub_1403441c0(E *f, __int64 top, __int64 hole, E *v){ while(hole>top){ __int64 p=(hole-1)>>1; if(!(f[p].k<v->k)) break; f[hole]=f[p]; hole=p; } f[hole]=*v; }
