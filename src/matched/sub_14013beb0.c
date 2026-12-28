typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
void sub_14013beb0(char *p, u64 a, u64 b)
{
    Q(p,0x58) = a;
    Q(p,0x60) = b;
}
