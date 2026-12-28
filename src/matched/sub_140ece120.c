typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(u64,int,int,u64,int,u64);
void sub_140ece120(F fn,u64 *a,int *b,int *c,u64 d,int *e,u64 g){ fn(*a,*b,*c,d,*e,g); }
