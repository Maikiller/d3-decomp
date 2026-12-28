extern void sub_1401d6040(void *, void *);

void sub_1401d5cd0(char *p, void *value)
{
    do {
        sub_1401d6040(p, value);
        p = *(char **)(p + 32);
    } while (p);
}
