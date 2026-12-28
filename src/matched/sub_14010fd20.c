int sub_140110f70(const char *, const char *);
unsigned char sub_14010fd20(const char *a, const char *b)
{
    if (a && b) return sub_140110f70(a, b) == 0;
    return 0;
}
