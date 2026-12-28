typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
void sub_1401b4180(const u16 *src, int shift, int i, u8 *out)
{
    int s = shift * 4;
    u8 v = (u8)((src[i] & (0xf << s)) >> s);
    out[3] = v << 4;
}
