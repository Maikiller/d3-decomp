extern int **sub_14036fb10(void);
extern int *sub_14010e1b0(void *);
extern void *sub_14073f020(int);
extern void sub_14053be50(void *);

void sub_1402b9880(void)
{
    int *obj = sub_14010e1b0(sub_14036fb10()[6]);
    int id = obj[142];
    if (id != -1) {
        void *item = sub_14073f020(id);
        if (item)
            sub_14053be50(item);
    }
}
