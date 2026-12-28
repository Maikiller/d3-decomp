typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(u64,u64,int,u64);
void sub_140ed1c50(F fn,u64 *a,u64 b,int *c,u64 d){ fn(*a,b,*c,d); }
