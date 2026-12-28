typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140d7b110(char *p, u32 *v)
{
    u32 k = *v;
    u32 r = 0;
    if (k & 1)
        r = 0x23;
    if ((k & 2) && p[0x1b9])
        r |= 0x80;
    if ((k & 4) && p[0x1ba])
        r |= 0x100;
    if ((k & 0x20) && p[0x368])
        r |= 0x1000;
    *v = r;
}
