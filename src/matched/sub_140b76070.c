extern void sub_140c1c2e0(char *, char **, int);
void sub_140b76070(char **p, __int64 *size) {
    char *base = *p;
    char *end;
    sub_140c1c2e0(base, &end, 0);
    if (size) *size = end - base;
}
