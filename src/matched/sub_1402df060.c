typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int a,b,c;} E;
E* sub_1402df060(E *f, E *l, E *d){ while(f!=l){ d->a=f->a; d->b=f->b; d->c=f->c; ++f; ++d; } return d; }
