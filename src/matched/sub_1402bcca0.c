extern int **sub_14036fb10(void);
extern int *sub_14010e1b0(void *);
extern void sub_1402bec10(void *, void *);

void sub_1402bcca0(void *arg)
{
    int *obj = sub_14010e1b0(sub_14036fb10()[6]);
    sub_1402bec10(arg, obj);
}
