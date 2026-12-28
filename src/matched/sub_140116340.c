typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
u8 sub_140116340(u8 **s, int i)
{
    return ((*s)[i >> 3] & (1 << (i & 7))) != 0;
}
