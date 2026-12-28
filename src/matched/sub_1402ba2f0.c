extern int **sub_14036fb10(void);
extern int *sub_14010e1b0(void *);
extern void sub_1404418e0(void *);

void sub_1402ba2f0(void)
{
    int *obj = sub_14010e1b0(sub_14036fb10()[6]);
    if (obj[50])
        sub_1404418e0(obj + 8);
}
