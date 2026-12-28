extern int **sub_14036fb10(void);
extern int *sub_14010e1b0(void *);
extern void *sub_1401c4cc0(void);
extern void sub_1401c3a00(void *, int);

void sub_1402b97c0(void)
{
    int *obj = sub_14010e1b0(sub_14036fb10()[6]);
    int id = obj[142];
    if (id != -1)
        sub_1401c3a00(sub_1401c4cc0(), id);
}
