extern "C" void sub_140173530(void *);
extern "C" void sub_1401756f0(void *, int);
extern "C" char *g_1416f5250;
extern "C" void sub_1404e0ff0()
{
    char *g = g_1416f5250;
    sub_140173530(*(void **)(g + 0xb88));
    sub_1401756f0(*(void **)(g + 0xb88), 0);
    *(void **)(g + 0xb88) = 0;
}
