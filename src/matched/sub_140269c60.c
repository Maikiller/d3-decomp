extern char *sub_140197d90(void);
extern char *sub_140197cc0(void *p);
extern int sub_140701fe0(int n);
extern void sub_1403c8a20(int n, void *p);
extern void sub_1402690d0(void *a, int b);
extern char g_1413efe20;
void sub_140269c60(void)
{
    char *y = sub_140197cc0(sub_140197d90() + 0x238);
    int v = *(int *)(y + 0xa70);
    sub_1403c8a20(sub_140701fe0((v != 0) + 0x127), &g_1413efe20);
    sub_1402690d0(y, v == 0);
}
