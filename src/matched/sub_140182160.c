void sub_140182160(char *s)
{
    while (*s) {
        if (*s == '/')
            *s = '\\';
        s++;
    }
}
