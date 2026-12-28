typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_140770400(char *p)
{
    if (p && (u32)(*(int*)(p+0xc) - 5) <= 1) return 1;
    return 0;
}
