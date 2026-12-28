typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { unsigned short a,b; u8 c,d; unsigned short e; int f,g; } T;
T* sub_1408bc7e0(T*a,T*s){ a->d=0; a->e=0; a->g=0; a->a=s->a; a->b=s->b; a->c=s->c; a->f=s->f; return a; }
