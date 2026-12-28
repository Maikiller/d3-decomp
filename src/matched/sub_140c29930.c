typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{void *s; int st;} St;
typedef struct{u8 p[0x28]; St *state; void *za; void *zf;} Z;
int sub_140c29930(Z *s){ St *st; if(s==0||s->za==0||s->zf==0) return 1; st=s->state; if(st==0||st->s!=s) return 1;
 if((u32)(st->st-0x3f34)>0x1f) return 1; return 0; }
