void sub_1401892b0(char *s, int len)
{
    char *p = s + ((__int64)len - 1);
    while (p >= s && *p == '0') {
        *p = 0;
        p--;
    }
    if (*p == '.' && p >= s)
        *p = 0;
}
