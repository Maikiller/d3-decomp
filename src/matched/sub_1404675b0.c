typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef void(*F)(int,void*,void*);
void sub_1404675b0(F*f,int*a,void*b,void*c){(*f)(*a,b,c);}
