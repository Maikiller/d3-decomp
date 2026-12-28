typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
i64 sub_140120110(i64 v)
{
    i64 q = v / 100;
    i64 r = q + 0x1bf53eb256d4000;
    if (v < 0 && v != q * 100)
        r--;
    return r;
}
