typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
char* sub_14024f950(char *p, u16 *idx, char **it)
{
    if (*idx == 0xffff) { *idx = 0; *it = *(char**)(p+0x120); }
    else { *it += 0x898; ++*idx; }
    if (*(u16*)(p+0x108) == 0xffff) return 0;
    while (*idx <= *(u16*)(p+0x108)) {
        if (*(int*)(*it + 56) != -1) return *it;
        *it += 0x898; ++*idx;
    }
    return 0;
}
