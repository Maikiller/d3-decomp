typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u8 p0[0x18]; int k; u8 p1[0x1c]; int a,b,c; u8 p2[4];} E;
E *sub_140ece0d0(E *f, E *l, E *v)
{
    for(; f!=l; ++f)
        if (f->k==v->k && f->a==v->a && f->b==v->b && f->c==v->c) break;
    return f;
}
