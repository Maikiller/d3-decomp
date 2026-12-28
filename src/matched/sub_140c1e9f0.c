extern void (*g_pfn)(void *);
void sub_140c1e9f0(void *a)
{
    g_pfn(*(void * *)((char *)a + (0)));
}
