typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{char *p; u64 n;} S;
int sub_140c34b10(S *s,u64 n){ if(n>s->n) return 0x2b; s->n=n; s->p[n]=0; return 0; }
