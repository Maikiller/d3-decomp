extern int g_14167dca0[];
extern int sub_1404038e0(void *);
extern void sub_1404040c0(void);
void sub_140403990(int i, int n)
{
    g_14167dca0[i] = n;
    if (sub_1404038e0(g_14167dca0) == i) sub_1404040c0();
}
