extern void sub_1404f8d40(void *);
extern char **sub_1403a1270(void);
extern void sub_1401d2960(void *);

void sub_1401d25d0(int id, char *p)
{
    sub_1404f8d40(p);
    if (id == *(int *)(sub_1403a1270()[4] + 0x190)) sub_1401d2960(p + 8);
}
