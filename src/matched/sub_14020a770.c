extern void *sub_14020b5c0(void *, void *);
extern void sub_14020da00(void *, void *, int);

void sub_14020a770(char *p, int i)
{
    char tmp[80];
    sub_14020da00(p, sub_14020b5c0(tmp, p + 32), i);
}
