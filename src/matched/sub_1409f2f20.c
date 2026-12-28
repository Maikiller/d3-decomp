extern void (*g_pfn)(void *);
void sub_1409f2f20(void *a)
{
    g_pfn(*(void * *)((char *)a + (0)));
}
