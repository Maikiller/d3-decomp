typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef __int64 (*Fn)(void *, void *, int, void *);
typedef struct { u8 pad[0x50]; Fn fn; } O;
__int64 sub_140dc1c20(O *o, void *a, void *b, int c, void *d)
{
    return o->fn(a, b, c, d);
}
