typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p[0x24]; u8 f;} E;
typedef struct{u8 p[0x1d8]; E *a[1];} S;
char sub_140c42dc0(S *s,int i){ E *e=s->a[i]; if(e&&e->f) return 1; return 0; }
