typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140d7c920(char *p, int *args)
{
    int x = args[0];
    if (x >= 0)
        *(int *)(p + 0x1f4) = x;
}
