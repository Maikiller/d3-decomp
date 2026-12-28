#pragma code_seg(".aux")
static __forceinline int l4(int t)
{
    if (t == 0x25)
        return 1;
    return t == 1;
}
static __forceinline int l3(int t)
{
    if (t == 2)
        return 1;
    return l4(t);
}
static __forceinline int l2(int t)
{
    if (t == 4)
        return 1;
    return l3(t);
}
static __forceinline int l1(int t)
{
    if (t == 3)
        return 1;
    return l2(t);
}
#pragma code_seg()
int sub_140519de0(void *s, int t)
{
    if (t == 0x21)
        return 1;
    return l1(t);
}
