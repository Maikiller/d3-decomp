typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(int,u64,u64);
void sub_140edb220(F *fn,int *a,u64 *b,u64 c){ F f=*(F volatile*)fn; f(*a,*b,c); }
