typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void* sub_14083a880(char *p, int i)
{
    if (i == 1) return *(void**)(p+0x20);
    if (i == 2) return *(void**)(p+0x28);
    return *(void**)(p+0x18);
}
