int sub_140110f60(const char *, const char *);
unsigned char sub_14010fcf0(const char *a, const char *b)
{
    if (a && b) return sub_140110f60(a, b) == 0;
    return 0;
}
