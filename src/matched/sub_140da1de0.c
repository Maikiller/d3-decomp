typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
void sub_140da1de0(u8 **pp, u8 *end)
{
    u8 *p = *pp;
    while (p < end && *p != '\r' && *p != '\n')
        p++;
    *pp = p;
}
