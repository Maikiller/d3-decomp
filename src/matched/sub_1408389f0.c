typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
char* sub_1408389f0(char *p, int i)
{
    return *(char**)(p+0x20) + (long long)i * 8;
}
