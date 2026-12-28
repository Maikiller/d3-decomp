extern int **sub_14036fb10(void);
extern int *sub_14010e1b0(void *);
extern void sub_1402f8b90(void *);

void sub_1402bbc80(void)
{
    int *obj = sub_14010e1b0(sub_14036fb10()[6]);
    if (obj[50]) {
        int *data = sub_14036fb10()[6];
        data[144] = 1;
        sub_1402f8b90(data);
    }
}
