typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140d8c460(int a, int b, int c, int d)
{
    return ((d - b) >> 16) * (a >> 16) - ((c - a) >> 16) * (b >> 16);
}
