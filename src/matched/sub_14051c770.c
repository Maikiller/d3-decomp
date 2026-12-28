#pragma code_seg(".aux")
static __forceinline int l2(int t)
{
    if (t == 0x25)
        return 1;
    return t == 1;
}
static __forceinline int l1(int t)
{
    if (t == 2)
        return 1;
    return l2(t);
}
#pragma code_seg()
int sub_14051c770(void *s, int t)
{
    if (t == 0x37)
        return 1;
    return l1(t);
}
