extern "C" void sub_14024d670(void *);
extern "C" void sub_1401756f0(void *, int);
extern "C" char *g_1416f5250;
extern "C" void sub_1404e70c0()
{
    char *g = g_1416f5250;
    sub_14024d670(*(void **)(g + 0xa88));
    sub_1401756f0(*(void **)(g + 0xa88), 0);
    *(void **)(g + 0xa88) = 0;
}
