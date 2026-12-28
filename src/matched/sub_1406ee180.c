struct T { int k, v; };
extern T g_14107aba0[];
int sub_1406ee100(void);
int sub_140701fe0(int);
int sub_1406ee180(int id)
{
    int n = sub_1406ee100();
    for (int i = 0; i < n; i++)
        if (g_14107aba0[i].k == id) return sub_140701fe0(g_14107aba0[i].v);
    return -1;
}
