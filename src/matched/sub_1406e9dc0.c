__int64 sub_14011fc20(void *);
bool sub_1406e9dc0(char *p)
{
    if (!*(__int64 *)(p + 0x8))
        return false;
    return *(__int64 *)(p + 0x8) < sub_14011fc20(p);
}
