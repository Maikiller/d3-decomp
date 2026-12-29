char sub_140c0c9d0(void *, unsigned __int64);
char sub_140bf8a30(void *);

char sub_140bf97e0(char *p, unsigned n)
{
    char ok = sub_140c0c9d0(p + 0x8, n);
    if (!ok)
        return sub_140bf8a30(p);
    return ok;
}
