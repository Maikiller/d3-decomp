typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
unsigned char sub_140b2fbf0(char *c)
{
    if (*(u64*)(c+0x18) && !*(u64*)(c+0x1b0)) return 0;
    return 1;
}

