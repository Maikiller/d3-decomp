typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u32 x,y,z; float a,b;} S; typedef struct{u32 x,y,z;} V;
void sub_140eb4f10(S *d,const V *s,float a,float b){ d->x=s->x; d->y=s->y; d->z=s->z; d->a=a; d->b=b; }
