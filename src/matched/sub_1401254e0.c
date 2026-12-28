typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define D(p,o) (*(u32*)((char*)(p)+(o)))
void sub_1401254e0(char *p, u32 *a, u32 *b)
{
    if (D(p,0x5c) > 6) {
        *a = D(p,0x90);
        *b = D(p,0x94);
    }
}
