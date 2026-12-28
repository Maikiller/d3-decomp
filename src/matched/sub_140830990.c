typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_140830990(char *p, int k)
{
    u32 i;
    for (i = 0; i < *(u64*)(p+0x10); i++)
        if ((*(int**)(p+8))[i] == k) return 1;
    return 0;
}
