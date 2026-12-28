extern char g_1413ef660[];
void sub_1403531f0(void *);

extern "C" void sub_140fb9a80(void *p)
{
    *(void *volatile *)&p = g_1413ef660;
    sub_1403531f0(g_1413ef660);
}
