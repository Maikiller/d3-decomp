extern void (*g_pfn)(void *);
void sub_140ad1690(void *a)
{
    g_pfn(*(void * *)((char *)a + (0)));
}
