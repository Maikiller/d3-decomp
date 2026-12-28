extern int sub_1406ee100(void);
extern int sub_140701fe0(int);
struct E { int id; int key; };
extern struct E g_14107aba0[];
int sub_1406ee040(int k)
{
    int n = sub_1406ee100();
    int i;
    for (i = 0; i < n; i++)
        if (sub_140701fe0(g_14107aba0[i].key) == k)
            return g_14107aba0[i].id;
    return -1;
}
