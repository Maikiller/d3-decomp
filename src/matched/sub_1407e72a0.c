typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_1407e72a0(char *p)
{
    int s = *(int*)(p+0x38);
    if (s == 0 || (u32)(s - 7) <= 1) return 0;
    return s != 10;
}
