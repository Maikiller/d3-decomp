extern int *g_1416c9490;
extern int sub_140565980(void);
extern void sub_140566780(int);
void sub_140566740(int x) {
    *(int *)((char *)g_1416c9490 + 0x8) = x < 0 ? 0 : (x > 1 ? 1 : x);
    int index = sub_140565980();
    sub_140566780(g_1416c9490[index + (__int64)3]);
}
