typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
void sub_14011e2a0(char *p, u64 v)
{
    Q(p,8) += v;
}
