typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{char *p; u64 n;} S;
void sub_140c34af0(S *s){ if(s->n) *s->p=0; s->n=0; }
