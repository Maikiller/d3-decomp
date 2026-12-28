typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; u32 f;} T;
typedef struct N{T *t; struct N *up;} N;
typedef struct{u8 p[0x1d8]; N *a[1];} S;
char sub_140c42de0(S *s,int i){ if(s){ N *n=s->a[i]; while(n){ u32 f=n->t->f; if(f&4) return 1; if(f&3) break; n=n->up; } } return 0; }
