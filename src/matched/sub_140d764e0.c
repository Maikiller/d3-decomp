typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140d764e0(char *p, char *m)
{
    *(char **)(p + 0x90) = m;
    *(int *)(p + 0x88) = *(int *)(m + 0x24);
}
