int sub_140110f60(const char *, const char *);
int sub_14010f4a0(const char *a, const char *b)
{
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    return sub_140110f60(a, b);
}
