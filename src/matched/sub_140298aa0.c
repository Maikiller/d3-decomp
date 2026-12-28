typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef char (*C)(void*,void*);
void* sub_140298aa0(void *a, void *b, void *c, C less)
{
    if (less(a,b)) {
        if (less(b,c)) return b;
        if (less(a,c)) return c;
        return a;
    }
    if (less(a,c)) return a;
    if (less(b,c)) return c;
    return b;
}
