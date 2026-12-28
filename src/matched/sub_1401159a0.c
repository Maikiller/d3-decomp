typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
unsigned char sub_1401159a0(char *p)
{
    return Q(p,0x50) == 0;
}
