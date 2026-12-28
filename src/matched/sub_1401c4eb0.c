extern char *g_obj;
extern int g_a, g_b;
char *sub_1401c96b0(int);
int f(int id)
{
    int k = id;
    if (k == g_b) k = g_a;
    int *ids = *(int **)(g_obj + 0xb28);
    char *tbl = *(char **)(sub_1401c96b0(id) + 0x140);
    if (ids && tbl) {
        for (unsigned i = 0; i < 1; i++)
            if (ids[i] != -1 && k == *(int *)(tbl + (__int64)ids[i] * 0xe7f0 + 0x68)) return 1;
    }
    return 0;
}
