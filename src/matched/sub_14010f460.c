int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
int sub_14010f460(const char *a, const char *b)
{
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    return strcmp(a, b);
}
