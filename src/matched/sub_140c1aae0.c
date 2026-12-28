typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; u16 *b; u16 *p; u64 cap;} S;
void sub_140c1aae0(S *s,u16 c,u64 n){ while(n){ n--; if((u64)(s->p-s->b)>=s->cap) break; *s->p=c; s->p++; } }
