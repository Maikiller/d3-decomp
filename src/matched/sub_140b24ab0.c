typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int a,b,c,d; } R; typedef struct { int x,y; } P;
R *sub_140b24ab0(char *c, R *o, P *p)
{
    int y = p->y, x = p->x;
    y -= *(int*)(c+0x78);
    o->c = x; o->d = y; o->a = 0; o->b = 100;
    return o;
}
