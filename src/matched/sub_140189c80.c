int sub_140189c80(char *p)
{
    *(unsigned __int64 *)(p + 0x18) = (*(unsigned __int64 *)(p + 0x18) + 7) & ~7ui64;
    return 0;
}
