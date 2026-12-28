extern void (*g_pfn)(unsigned short);
void sub_140eadd50(void *a)
{
    g_pfn(*(unsigned short *)((char *)a + (2)));
}
