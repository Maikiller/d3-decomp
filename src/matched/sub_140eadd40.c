extern void (*g_pfn)(int);
void sub_140eadd40(void *a)
{
    g_pfn(*(int *)((char *)a + (4)));
}
