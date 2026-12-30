extern int *g_1416ea0e0;
extern __int64 g_1416ea0e8;
extern __declspec(noalias) int *sub_1401bf850(int *, int *, const int *);
extern void sub_1401d8780(int *, int *);
void sub_1405a9df0(int v) {
    int *p = g_1416ea0e0;
    int *last = sub_1401bf850(p, p + g_1416ea0e8, &v);
    sub_1401d8780(p, last);
}
