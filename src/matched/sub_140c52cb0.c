typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p[0x154]; u8 k;} S;
int sub_140c52cb0(S *s,u8 f){ return ((f&1)&&(s->k&0x10))||((f&2)&&(s->k&0x20)); }
