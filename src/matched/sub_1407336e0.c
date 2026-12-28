extern __int64 sub_14017e180(void *s);
extern const char *sub_14017dce0(void *s);
extern int sub_14077ccb0(const char *s);

int sub_1407336e0(void *a, void *b, void *c, unsigned int *d)
{
    unsigned int v = sub_14017e180(c) ? sub_14077ccb0(sub_14017dce0(c)) : 0;
    *d = v;
    if (sub_14017e180(c) && v + 1 <= 1)
        return 0;
    return 1;
}
