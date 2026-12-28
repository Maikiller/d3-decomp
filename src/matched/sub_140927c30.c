typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
unsigned short _byteswap_ushort(unsigned short);
#pragma intrinsic(_byteswap_ushort)
u8 sub_140927c30(u8 *out, u8 *in, u64 n)
{
    if (n < 5) return 0;
    out[0] = in[0];
    *(u16*)(out+2) = *(u16*)(in+1);
    *(u16*)(out+4) = _byteswap_ushort(*(u16*)(in+3));
    return 1;
}
