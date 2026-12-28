typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p[0x58]; int v;} S;
bool sub_140c31da0(S *s){ return s->v!=1 && s->v!=16; }
