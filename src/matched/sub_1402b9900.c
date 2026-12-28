extern int **sub_14036fb10(void);
extern int *sub_14010e1b0(void *);
extern void sub_140310260(void *, int, int);

void sub_1402b9900(void)
{
    int *obj = sub_14010e1b0(sub_14036fb10()[6]);
    if (obj[50])
        sub_140310260(obj + 6, 0, 0);
}
