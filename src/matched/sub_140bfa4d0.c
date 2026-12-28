typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
struct K { u32 a, b; };
bool sub_140bfa4d0(const K &x, const K &y)
{
    return x.a < y.a || (x.a == y.a && x.b < y.b);
}
