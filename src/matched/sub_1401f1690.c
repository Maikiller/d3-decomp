extern void sub_14017dac0(void *, void *);
extern void sub_14017dba0(void *, void *);
extern void *sub_14017dce0(void *);
extern void sub_14017db80(void *);

void sub_1401f1690(char *p)
{
    __int64 tmp[3];
    sub_14017dac0(tmp, *(void **)p);
    sub_14017dba0(p + 8, tmp);
    *(void **)p = sub_14017dce0(p + 8);
    sub_14017db80(tmp);
}
