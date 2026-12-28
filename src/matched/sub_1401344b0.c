typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
u64 sub_1401344b0(char *p)
{
    return *(u64 *)Q(p,0x58);
}
