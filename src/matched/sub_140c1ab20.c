typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; char *b; char *p; u64 cap; u64 cnt;} S;
int sub_140c1ab20(S *s){ if(s->cap){ if(s->cnt>=s->cap) s->p=s->b+(s->cap-1); *s->p=0; } return (int)s->cnt; }
