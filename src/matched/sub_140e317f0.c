typedef void (*F)(void *, int);
void sub_140e317f0(char **t)
{
    char *p = t[0], *e = t[1];
    for (; p != e; p += 0x60)
        (**(F **)p)(p, 0);
}
