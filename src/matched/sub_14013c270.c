typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define D(p,o) (*(u32*)((char*)(p)+(o)))
void sub_14013c270(char *p, u32 v)
{
    D(p,0x30) = v;
}
