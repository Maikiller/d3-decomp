extern "C" void sub_14024d670(void *);
extern "C" void sub_1401756f0(void *, int);
extern "C" char *g_1416f5250;
extern "C" void sub_1404c8310()
{
    char *g = g_1416f5250;
    sub_14024d670(*(void **)(g + 0xa38));
    sub_1401756f0(*(void **)(g + 0xa38), 0);
    *(void **)(g + 0xa38) = 0;
}
