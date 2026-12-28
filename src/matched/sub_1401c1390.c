int sub_1401c4e30(void *);
int sub_1401c4d60(void);
int sub_1402623e0(int);
int sub_1401c1390(char *p)
{
    if (sub_1401c4e30(p)) return sub_1402623e0(sub_1401c4d60());
    return *(int *)(p + 0xd680);
}
