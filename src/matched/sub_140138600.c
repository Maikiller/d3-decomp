typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define D(p,o) (*(u32*)((char*)(p)+(o)))
u8 sub_140138600(char *p, int v)
{
    return v == (int)D(p,0x1c);
}
