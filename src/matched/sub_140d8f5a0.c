typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { double d[5]; } S;
void sub_140d8f5a0(char *p)
{
    char *d = *(char **)(p + 0x10);
    if (d)
        *(S *)(d + 0x98) = **(S **)(p + 0x20);
}
