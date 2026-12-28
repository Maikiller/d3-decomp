char *sub_140e39ad0(char *t)
{
    char *r = t + 0x40;
    if (*(unsigned __int64 *)(t + 0x58) > 0xf)
        r = *(char **)r;
    return r;
}
