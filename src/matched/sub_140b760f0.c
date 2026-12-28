extern __int64 sub_140c1c810(char *, char **, int, int);
__int64 sub_140b760f0(char **p, __int64 *count, int base)
{
    char *end;
    char *start = *p;
    __int64 value = sub_140c1c810(start, &end, base, 0);
    if (count)
        *count = end - start;
    return value;
}
