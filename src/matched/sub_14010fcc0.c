extern int (*imp_140fc2630)(const char *, const char *);
unsigned char sub_14010fcc0(const char *a, const char *b)
{
    if (a && b) return imp_140fc2630(a, b) == 0;
    return 0;
}
