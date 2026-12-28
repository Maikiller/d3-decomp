int *sub_140739780(void);
int sub_140769cf0(int);
int sub_14075f460(void)
{
    int *p = sub_140739780();
    if (*p != 1)
        return 0;
    return sub_140769cf0(p[25]);
}
