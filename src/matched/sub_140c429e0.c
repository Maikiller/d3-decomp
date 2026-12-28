typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; u32 f;} T;
typedef struct N{T *t; struct N *up;} N;
char sub_140c429e0(N *n){ while(n){ u32 f=n->t->f; if(f&2) return 1; if(f&1) break; n=n->up; } return 0; }
