void sub_14071e2d0(void), sub_1408331a0(void), sub_14071e250(void);
extern int g_141707b10;
extern char *(*g_140fc18f0)(int);

int sub_140832e70(void)
{
    sub_14071e2d0();
    *(int *)(g_140fc18f0(g_141707b10) + 0xa0) = 3;
    sub_1408331a0();
    sub_14071e250();
    return 0;
}
