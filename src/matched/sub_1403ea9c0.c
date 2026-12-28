extern void sub_1403ea9b0(void **, void *);

void **sub_1403ea9c0(void **p, void *value, void *arg)
{
    sub_1403ea9b0(&value, arg);
    *p = value;
    return p;
}
