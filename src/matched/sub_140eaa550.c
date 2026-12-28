extern void (*g_pfn)(void *);
void sub_140eaa550(void *a)
{
    g_pfn(*(void * *)((char *)a + (0)));
}
