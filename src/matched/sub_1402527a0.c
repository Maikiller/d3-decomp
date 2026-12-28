typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int a,b;} P;
P* sub_1402527a0(P *f, P *l, P *d){ while(f!=l){ int b=f->b; d->a=f->a; d->b=b; ++f; ++d; } return d; }
