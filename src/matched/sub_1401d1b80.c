extern int sub_1401d1a90(void *, void *);
extern void sub_1401e2630(void *, void *);

int sub_1401d1b80(void *p, void *q)
{
    __int64 value;
    if (!sub_1401d1a90(p, &value)) return 0;
    sub_1401e2630(&value, q);
    return 1;
}
