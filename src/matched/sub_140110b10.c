char *sub_140c74380(const char *, int);
const char *sub_140110b10(const char *s)
{
    char *p = sub_140c74380(s, '$');
    if (p) { *p = '%'; return p; }
    return s;
}
