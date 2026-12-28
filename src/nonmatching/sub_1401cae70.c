extern char *g_1416f5250;
extern int sub_1406ec1b0(void);
extern void *sub_14018e670(void);
extern void *sub_1401d1160(void *);
extern void sub_140195260(void *);

void sub_1401cae70(void)
{
    int *flag = (int *)(g_1416f5250 + 0x7a0);
    if (sub_1406ec1b0()) {
        sub_140195260(sub_1401d1160(sub_14018e670()));
        *flag = 0;
    } else {
        *flag = 1;
    }
}
