extern void sub_1401102e0(char **);

int sub_1401f3040(char *p, unsigned count)
{
    char *start = p;
    for (unsigned i = 0;
    *p && i < count;
    ++i)
        sub_1401102e0(&p);
    return (int)(p - start);
}
