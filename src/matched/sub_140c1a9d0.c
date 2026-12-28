typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; char *b; char *p; u64 cap; u64 cnt;} S;
void sub_140c1a9d0(S *s,const char *src,u64 n){ s->cnt+=n; if(s->b){ while(n){ n--; if((u64)(s->p-s->b)>=s->cap) break; *s->p=*src++; s->p++; } } }
