typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
void sub_140139390(char *p)
{
    B(Q(p,8),0x28) = 1;
}
